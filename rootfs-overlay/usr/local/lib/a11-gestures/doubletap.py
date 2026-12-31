"""Double tap an empty spot on Phosh's lock or home screen to turn the screen off.

Taps on Phosh's own surfaces never reach other Wayland clients, so the taps
are read from the touchscreen's evdev node (readable by the seat user through
/etc/udev/rules.d/70-a11-touchscreen-uaccess.rules). What lies under the
finger comes from Phosh's accessibility tree (AT-SPI): only a spot where no
button, key, entry or other control is counts as empty.
"""
import fcntl
import os
import struct

import gi

gi.require_version("Atspi", "2.0")
from gi.repository import Atspi, Gio, GLib  # noqa: E402

EVENT = struct.Struct("llHHi")  # struct input_event on 64-bit
EV_SYN, EV_ABS = 0, 3
ABS_MT_SLOT, ABS_MT_POSITION_X, ABS_MT_POSITION_Y, ABS_MT_TRACKING_ID = 0x2F, 0x35, 0x36, 0x39

# Roles that are only decoration or layout; anything else under the finger is
# something to tap, and a double tap there is left alone.
EMPTY_ROLES = {
    "filler", "panel", "label", "frame", "icon", "image", "viewport", "scroll pane",
    "separator", "layered pane", "window", "unknown", "application", "redundant object",
    "section", "static", "heading",
}
TAP_MAX_MS = 250  # finger down this long or less is a tap
TAP_MAX_MOVE = 12  # points the finger may wander during a tap
TOP_BAR = 32  # points


def eviocgabs(fd, code):
    req = (2 << 30) | (24 << 16) | (ord("E") << 8) | (0x40 + code)
    buf = fcntl.ioctl(fd, req, bytes(24))
    _value, lo, hi, *_ = struct.unpack("6i", buf)
    return lo, hi


def find_touchscreen():
    """The first event node udev tags as a touchscreen."""
    for name in sorted(os.listdir("/dev/input")):
        if not name.startswith("event"):
            continue
        rdev = os.stat("/dev/input/" + name).st_rdev
        try:
            with open(f"/run/udev/data/c{os.major(rdev)}:{os.minor(rdev)}") as f:
                if "E:ID_INPUT_TOUCHSCREEN=1" in f.read().split("\n"):
                    return "/dev/input/" + name
        except OSError:
            continue
    return None


class DoubleTap:
    def __init__(self, conf, gestures, log, note):
        self.g, self.log, self.note = gestures, log, note
        self.places = {p.strip() for p in conf.get("places", "lockscreen, home").split(",")}
        self.interval = conf.getint("interval", 350) / 1000
        self.slop = conf.getint("slop", 30)
        dev = conf.get("device", "auto").strip()
        dev = find_touchscreen() if dev == "auto" else dev
        if not dev:
            raise OSError("no touchscreen found")
        self.fd = os.open(dev, os.O_RDONLY | os.O_NONBLOCK | os.O_CLOEXEC)
        self.xr = eviocgabs(self.fd, ABS_MT_POSITION_X)
        self.yr = eviocgabs(self.fd, ABS_MT_POSITION_Y)
        self.slot, self.slots = 0, {}  # slot -> [x, y] while a finger is down
        self.tap = None  # the finger being watched: start time/pos, max move, extra fingers
        self.last = None  # (time up, x, y) of the previous tap
        self.bus = Gio.bus_get_sync(Gio.BusType.SESSION)
        self.system = Gio.bus_get_sync(Gio.BusType.SYSTEM)
        note(f"double tap: {dev}, places {', '.join(sorted(self.places))}")

    # --- evdev
    def read(self):
        try:
            data = os.read(self.fd, EVENT.size * 64)
        except BlockingIOError:
            return
        for off in range(0, len(data) - EVENT.size + 1, EVENT.size):
            sec, usec, etype, code, value = EVENT.unpack_from(data, off)
            t = sec + usec / 1e6
            if etype == EV_ABS:
                if code == ABS_MT_SLOT:
                    self.slot = value
                elif code == ABS_MT_TRACKING_ID:
                    if value < 0:
                        self.slots.pop(self.slot, None)
                    else:
                        self.slots[self.slot] = [None, None]
                elif code in (ABS_MT_POSITION_X, ABS_MT_POSITION_Y) and self.slot in self.slots:
                    self.slots[self.slot][code - ABS_MT_POSITION_X] = value
            elif etype == EV_SYN and code == 0:
                self.frame(t)

    def norm(self, x, y):
        return ((x - self.xr[0]) / max(1, self.xr[1] - self.xr[0]),
                (y - self.yr[0]) / max(1, self.yr[1] - self.yr[0]))

    def frame(self, t):
        fingers = [p for p in self.slots.values() if p[0] is not None and p[1] is not None]
        if self.tap is None:
            if len(fingers) == 1:
                fx, fy = self.norm(*fingers[0])
                self.tap = {"t0": t, "x": fx, "y": fy, "move": 0.0, "multi": False}
            return
        if len(fingers) > 1:
            self.tap["multi"] = True
        if fingers:
            fx, fy = self.norm(*fingers[0])
            # movement in points, using a 360x780 screen as the yardstick
            self.tap["move"] = max(self.tap["move"], abs(fx - self.tap["x"]) * 360,
                                   abs(fy - self.tap["y"]) * 780)
            return
        tap, self.tap = self.tap, None  # all fingers up
        if tap["multi"] or (t - tap["t0"]) * 1000 > TAP_MAX_MS or tap["move"] > TAP_MAX_MOVE:
            self.last = None
            return
        last, self.last = self.last, (t, tap["x"], tap["y"])
        if last and tap["t0"] - last[0] <= self.interval and \
                abs(tap["x"] - last[1]) * 360 <= self.slop and abs(tap["y"] - last[2]) * 780 <= self.slop:
            self.last = None
            self.double_tap(tap["x"], tap["y"])

    # --- what is under the finger
    def call(self, name, path, iface, method, args=None, sig=None):
        return self.bus.call_sync(name, path, iface, method, args, sig and GLib.VariantType(sig),
                                  Gio.DBusCallFlags.NONE, 2000, None)

    def prop(self, path, iface, name):
        r = self.system.call_sync(
            "org.freedesktop.login1", path, "org.freedesktop.DBus.Properties", "Get",
            GLib.Variant("(ss)", (iface, name)), GLib.VariantType("(v)"),
            Gio.DBusCallFlags.NONE, 2000, None)
        return r.unpack()[0]

    def locked(self):
        """logind's LockedHint for the user's Wayland session (Phosh sets it)."""
        for _sid, path in self.prop(f"/org/freedesktop/login1/user/_{os.getuid()}", "org.freedesktop.login1.User", "Sessions"):
            if self.prop(path, "org.freedesktop.login1.Session", "Type") == "wayland":
                return self.prop(path, "org.freedesktop.login1.Session", "LockedHint")
        return False

    def phosh_frames(self):
        desktop = Atspi.get_desktop(0)
        for i in range(desktop.get_child_count()):
            app = desktop.get_child_at_index(i)
            if app is not None and app.get_name() == "phosh":
                return [app.get_child_at_index(j) for j in range(app.get_child_count())]
        return []

    @staticmethod
    def hit(frame, x, y):
        """Roles from the frame down to the deepest widget at window point x, y."""
        roles, acc = [], frame
        for _ in range(40):
            roles.append(f"{acc.get_role_name()}:{acc.get_name() or ''}")
            comp = acc.get_component_iface()
            nxt = comp.get_accessible_at_point(int(x), int(y), Atspi.CoordType.WINDOW) if comp else None
            if nxt is None or nxt == acc:
                break
            acc = nxt
        return roles

    @staticmethod
    def size(acc):
        e = acc.get_component_iface().get_extents(Atspi.CoordType.WINDOW)
        return e.width, e.height

    def targets(self, fx, fy):
        """(frame, window x, window y) to check, or None when this is not a place for it."""
        frames = self.phosh_frames()
        if not frames:
            return None
        sizes = [self.size(f) for f in frames]
        sw, sh = max(w for w, _ in sizes), max(h for _, h in sizes)  # full-screen surfaces = screen
        x, y = fx * sw, fy * sh
        lock = next((f for f in frames if f.get_name() == "phosh lockscreen"), None)
        if self.locked():
            return [(lock, x, y)] if lock is not None and "lockscreen" in self.places else None
        if "home" not in self.places or self.g.active_app() is not None:
            return None
        if y < TOP_BAR:
            return None  # one tap on the top bar opens quick settings
        out = []
        for f in frames:
            if f is lock or f.get_name() == "phosh panel" or f.get_child_count() == 0:
                continue
            w, h = sizes[frames.index(f)]
            out.append((f, x, y - (sh - h)))  # Phosh's surfaces here sit at the bottom of the screen
        return out

    def double_tap(self, fx, fy):
        try:
            targets = self.targets(fx, fy)
            if not targets:
                self.log(f"double tap at {fx:.2f},{fy:.2f}: not on the lock or home screen")
                return
            for frame, x, y in targets:
                roles = self.hit(frame, x, y)
                deepest = roles[-1].split(":", 1)[0]
                if deepest not in EMPTY_ROLES:
                    self.note(f"double tap on {' > '.join(roles[-2:])}: left alone")
                    return
            self.note(f"double tap on empty space ({fx:.2f},{fy:.2f}): screen off")
            self.screen_off()
        except GLib.Error as e:
            self.note(f"double tap: {e.message}")

    def screen_off(self):
        if not self.locked():
            self.call("org.gnome.ScreenSaver", "/org/gnome/ScreenSaver", "org.gnome.ScreenSaver", "Lock")
        self.call("org.gnome.Mutter.DisplayConfig", "/org/gnome/Mutter/DisplayConfig",
                  "org.freedesktop.DBus.Properties", "Set",
                  GLib.Variant("(ssv)", ("org.gnome.Mutter.DisplayConfig", "PowerSaveMode",
                                         GLib.Variant("i", 3))))
