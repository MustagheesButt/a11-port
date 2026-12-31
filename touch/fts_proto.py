#!/usr/bin/env python3
"""Userspace prototype for the FocalTech FT8615 touch controller on the Galaxy A11.

Talks to the chip through spidev, drives reset (GPIO 64) and reads the interrupt line
(GPIO 65) through the GPIO character device. Protocol recovered from the stock
Samsung kernel (focaltech SPI driver).

  fts_proto.py bootid [cs]       reset, enter the boot ROM, print the boot ID
  fts_proto.py load [cs] [fw]    upload the firmware into RAM and start it
  fts_proto.py touch [cs] [fw]   load, then print touch reports
"""
import fcntl, os, struct, sys, time, ctypes

RESET_GPIO, IRQ_GPIO = 64, 65
SPEED = 6000000
FW = "/lib/firmware/focaltech/ft8615_hlt_boe.bin"

# ---------------------------------------------------------------- GPIO (uAPI v2)
def _iowr(t, nr, size):
    return (3 << 30) | (size << 16) | (t << 8) | nr

GPIO_V2_GET_LINE = _iowr(0xB4, 0x07, 592)
GPIO_V2_LINE_GET_VALUES = _iowr(0xB4, 0x0E, 16)
GPIO_V2_LINE_SET_VALUES = _iowr(0xB4, 0x0F, 16)
FLAG_INPUT, FLAG_OUTPUT = 1 << 2, 1 << 3

def gpio_request(offset, flags, name):
    req = bytearray(592)
    struct.pack_into("<I", req, 0, offset)
    req[256:256 + len(name)] = name.encode()
    struct.pack_into("<Q", req, 288, flags)          # config.flags
    struct.pack_into("<I", req, 560, 1)              # num_lines
    fd = os.open("/dev/gpiochip0", os.O_RDWR)
    fcntl.ioctl(fd, GPIO_V2_GET_LINE, req)
    os.close(fd)
    return struct.unpack_from("<i", req, 588)[0]      # line fd

def gpio_set(lfd, v):
    fcntl.ioctl(lfd, GPIO_V2_LINE_SET_VALUES, struct.pack("<QQ", 1 if v else 0, 1))

def gpio_get(lfd):
    b = bytearray(struct.pack("<QQ", 0, 1))
    fcntl.ioctl(lfd, GPIO_V2_LINE_GET_VALUES, b)
    return struct.unpack_from("<Q", b, 0)[0] & 1

# ---------------------------------------------------------------- spidev
def spi_ioc_message(n):
    return (1 << 30) | ((32 * n) << 16) | (ord("k") << 8)

class Spi:
    def __init__(self, cs):
        dev = f"spi0.{cs}"
        drv = f"/sys/bus/spi/devices/{dev}/driver"
        if not os.path.exists(drv):
            open(f"/sys/bus/spi/devices/{dev}/driver_override", "w").write("spidev")
            open("/sys/bus/spi/drivers/spidev/bind", "w").write(dev)
        node = [d for d in os.listdir(f"/sys/bus/spi/devices/{dev}/spidev")][0]
        self.fd = os.open("/dev/" + node, os.O_RDWR)
        fcntl.ioctl(self.fd, 0x40016b01, struct.pack("B", 1))          # SPI_IOC_WR_MODE: mode 1 (CPHA)
        fcntl.ioctl(self.fd, 0x40046b04, struct.pack("<I", SPEED))     # max speed

    def xfer(self, tx):
        """One message: byte 0 alone (30 us delay after), then the rest, full duplex."""
        tx = bytes(tx)
        n = len(tx)
        txb = ctypes.create_string_buffer(tx, n)
        rxb = ctypes.create_string_buffer(n)
        a_tx, a_rx = ctypes.addressof(txb), ctypes.addressof(rxb)
        xf = struct.pack("<QQIIHBBBBBB", a_tx, a_rx, 1, SPEED, 30, 8, 0, 0, 0, 0, 0)
        if n > 1:
            xf += struct.pack("<QQIIHBBBBBB", a_tx + 1, a_rx + 1, n - 1, SPEED, 0, 8, 0, 0, 0, 0, 0)
        buf = bytearray(xf)
        fcntl.ioctl(self.fd, spi_ioc_message(len(xf) // 32), buf)
        time.sleep(150e-6)
        return rxb.raw

# ---------------------------------------------------------------- protocol
def crc16(data):
    crc = 0xFFFF
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ 0x8408 if crc & 1 else crc >> 1
    return crc

class Fts:
    def __init__(self, cs):
        self.spi = Spi(cs)
        self.app = False
        self.rst = gpio_request(RESET_GPIO, FLAG_OUTPUT, "fts-reset")
        self.irq = gpio_request(IRQ_GPIO, FLAG_INPUT, "fts-irq")
        gpio_set(self.rst, 1)

    def reset(self, settle_ms=0):
        gpio_set(self.rst, 0)
        time.sleep(0.001)
        gpio_set(self.rst, 1)
        if settle_ms:
            time.sleep(settle_ms / 1000)

    def wait_idle(self):
        want = 1 if self.app else 0
        for _ in range(100):
            time.sleep(150e-6)
            rx = self.spi.xfer([0x05, 0x00])
            if rx[1] & 0x81 == want:
                return rx[1]
        raise IOError("wait idle timeout (status %02x)" % rx[1])

    def _cmd(self, cmd, read, datalen):
        buf = list(cmd)
        if self.app:
            buf += [datalen >> 8, datalen & 0xFF]
        n = len(buf)
        assert n <= 12 and (n >= 1 or self.app)
        try:
            self.wait_idle()
        except IOError as e:
            if self.verbose: print("  (pre)", e)
        self.spi.xfer([0xC0, (0xA0 | n) if read else n] + buf)
        self.wait_idle()

    verbose = False

    def write(self, buf):
        buf = list(buf)
        if len(buf) == 1 or self.app:
            cmdlen = 1
        elif buf[0] in (0x85, 0xAE, 0xF2):
            cmdlen = 6
        elif buf[0] == 0xCC:
            cmdlen = 7
        else:
            cmdlen = 1
        cmd, data = buf[:cmdlen], buf[cmdlen:]
        self._cmd(cmd, False, len(data))
        if data:
            self.spi.xfer([0x3F] + data)

    def read(self, cmd, n):
        if cmd:                       # a read with no command is just the data phase
            self._cmd(cmd, True, n)
        rx = self.spi.xfer([0x3F] + [0] * (n + 2))
        data = rx[1:1 + n]
        crc = rx[1 + n] | rx[2 + n] << 8
        if crc != crc16(data):
            raise IOError("crc mismatch: got %04x want %04x data %s" % (crc, crc16(data), data.hex()))
        return data

    # boot ROM
    def enter_boot(self):
        for i in range(30):
            self.reset(8)
            for _ in range(3):
                try:
                    self.write([0x55])
                    time.sleep(0.008)
                    bid = self.read([0x90], 2)
                    print("  try %d: boot id %s" % (i, bid.hex()))
                    if bid[0] not in (0, 0xFF):
                        return bid
                except IOError as e:
                    print("  try %d:" % i, e)
        raise IOError("no boot id")

    def ecc_tp(self, addr, length):
        self.write([0xCC, addr >> 16 & 0xFF, addr >> 8 & 0xFF, addr & 0xFF,
                    length >> 16 & 0xFF, length >> 8 & 0xFF, length & 0xFF])
        time.sleep(0.002)
        for _ in range(100):
            if self.read([0xCE], 1)[0] == 0x00:
                break
            time.sleep(0.001)
        v = self.read([0xCD], 2)
        return v[0] << 8 | v[1]

    def load(self, fw):
        bid = self.enter_boot()
        code_len = fw[0x100] << 8 | fw[0x101]
        if code_len + (fw[0x102] << 8 | fw[0x103]) != 0xFFFF:
            raise ValueError("bad pram length in firmware header")
        pram = fw[:code_len]
        print("boot id %s, writing %d bytes" % (bid.hex(), len(pram)))
        pkt = 4092
        t0 = time.time()
        for off in range(0, len(pram), pkt):
            chunk = pram[off:off + pkt]
            n = len(chunk)
            self.write([0xAE, off >> 16 & 0xFF, off >> 8 & 0xFF, off & 0xFF, n >> 8, n & 0xFF] + list(chunk))
            time.sleep(0.003)
        print("written in %.2fs" % (time.time() - t0))
        host = 0
        for i in range(0, len(pram) - 1, 2):
            host ^= pram[i] << 8 | pram[i + 1]
            for _ in range(16):
                host = (host >> 1) ^ 0x8408 if host & 1 else host >> 1
        tp = self.ecc_tp(0, len(pram))
        print("ecc tp %04x host %04x" % (tp, host))
        if tp != host:
            raise IOError("ecc mismatch")
        # Start the firmware. The status poll after this command already sees the
        # running firmware (app-mode idle), which the boot-mode check calls a timeout.
        self.spi.xfer([0xC0, 0x01, 0x08])
        self.app = True
        self.wait_idle()
        time.sleep(0.2)

    def touch_loop(self, max_frames=None):
        frames = 0
        print("firmware id regs:", self.read([0xA6], 1).hex(), self.read([0xA3], 1).hex())
        last = None
        while True:
            if gpio_get(self.irq):
                time.sleep(0.002)
                continue
            d = self.read([], 90)          # the touch frame: a read with no command
            buf = b"\x01" + d
            if buf[2:5] == b"\xef\xef\xef":
                print("firmware crashed (0xEF)"); return
            n = buf[2] & 0x0F
            pts = []
            for i in range(10):
                b = 3 + 6 * i
                pid = buf[b + 2] >> 4
                if pid >= 10:
                    break
                ev = buf[b] >> 6
                x = (buf[b] & 0x0F) << 8 | buf[b + 1]
                y = (buf[b + 2] & 0x0F) << 8 | buf[b + 3]
                pts.append((pid, "DUC"[ev] if ev < 3 else "?", x, y, buf[b + 4], buf[b + 5] >> 4))
            s = "n=%d %s" % (n, pts)
            if s != last:
                print("%.2f %s" % (time.time(), s)); last = s
            frames += 1
            if max_frames and frames >= max_frames:
                return

def main():
    op = sys.argv[1] if len(sys.argv) > 1 else "bootid"
    cs = int(sys.argv[2]) if len(sys.argv) > 2 else 1
    fw = open(sys.argv[3] if len(sys.argv) > 3 else FW, "rb").read()
    f = Fts(cs)
    f.verbose = op == "bootid"
    if op == "bootid":
        print("boot id:", f.enter_boot().hex())
    elif op in ("load", "touch"):
        f.load(fw)
        if op == "touch":
            f.touch_loop(int(sys.argv[4]) if len(sys.argv) > 4 else None)

if __name__ == "__main__":
    main()
