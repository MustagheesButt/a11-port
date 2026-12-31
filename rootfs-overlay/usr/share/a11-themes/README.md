# a11 themes

Each folder here is a theme: `theme.ini` plus artwork. Apply one with the
**Themes** app or `a11-theme apply <folder>`; `a11-theme list` shows them all.
Phosh restarts to load it (back on the lock screen in about 30 s).

## Make your own
Copy a theme to `~/.local/share/a11-themes/<new-name>/` (a user folder of the
same name as a system one replaces it), edit `theme.ini`, apply it.
`a11-theme show <name>` prints every value after defaults are filled in.

## theme.ini
```ini
[Theme]
Name=My Theme            ; shown in the Themes app
Description=One line
Variant=light            ; light or dark: sets the colour scheme for apps
Font=Nunito              ; interface font (any installed family)
Font_Size=11
Clock_Font=Nunito        ; lock screen clock
Clock_Weight=900
Clock_Spacing=-2px
Radius=24                ; corner radius of cards, drawers, quick settings
Key_Radius=14            ; keyboard keys
Adw_Accent=pink          ; libadwaita's named accent, for apps that only read that
Wallpaper=wallpaper.svg  ; SVG or PNG, rendered to 720x1560
Lockscreen=lock.svg      ; optional, defaults to Wallpaper
Stock=false              ; true: no overrides at all (the "phosh" theme)

[Colors]                 ; any CSS colour; {other_key} refers to another value
bg=...  bg_solid=...  fg=...  surface=...  surface_alt=...  border=...
accent=...  accent2=...  accent_fg=...  accent_text=...
lock_fg=...  lock_hint=...  lock_hint_shadow=...  text_shadow=...  clock_shadow=...
keypad_bg=...  card_shadow=...
kbd_bg=...  key_bg=...  key_fg=...  key_special=...  key_active=...  key_shadow=...
app_bg=...  app_fg=...  app_view=...  app_header=...  app_card=...

[GSettings]              ; optional, applied as they are
org.gnome.desktop.interface icon-theme = 'Adwaita'
```
Every key is optional; `DEFAULTS` at the top of `/usr/local/bin/a11-theme` lists
them with their defaults. `extra-gtk3.css` and `extra-gtk4.css` in a theme folder
are appended to the generated stylesheets, for anything the keys don't cover.

## What it writes
- `~/.config/gtk-3.0/a11-theme.css`: Phosh (shell, lock screen) and squeekboard,
  from `_templates/gtk3.css`.
- `~/.config/gtk-4.0/a11-theme.css`: GTK4/libadwaita apps, from `_templates/gtk4.css`.
- Both `gtk.css` files get one `@import` line; anything else in them is kept.
- GNOME settings: colour scheme, accent, font, wallpaper (home and lock screen).
