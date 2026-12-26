# lilith (Shnyagotron's fork)

A minimalist, suckless-style **wlroots-0.20** Wayland compositor in pure C with an **infinite/zoomable canvas** per monitor, built-in `fcft`/`pixman` status bar, dynamic daemonless theming, and multi-monitor improvements.

Companion dotfiles, scripts, and theming live in **[Shnyagotron/lilith-dotfiles](https://github.com/Shnyagotron/lilith-dotfiles)**.

## Demo

https://github.com/user-attachments/assets/568c3fc2-9916-476a-a33c-72f88000537f

https://github.com/user-attachments/assets/ccb3d978-e488-4dce-bd14-9f4557ea9833

## What's New in This Fork

- **wlroots-0.20 + XWayland support**: updated XWayland cursor handling (`wlr_xwayland_set_cursor` with `wlr_buffer`) and proper X11 window border initialization (`ibw`/`obw`/`bw`)
- **Multi-monitor overhaul**:
  - **Independent canvas (pan & zoom) per monitor** with **shared workspaces (`Win + 1..9`)** synchronized across all displays
  - **Hybrid window clipping**: windows clip cleanly at monitor boundaries during panning/zooming (like Niri), while windows intentionally stretched or drawn across 2+ screens (`span_mons`) render seamlessly across all monitors without clipping
  - Direct monitor focus (`Win + Alt + 1..9`) and window send (`Win + Alt + Shift + 1..9`) sorted left-to-right, plus cursor warping for `sloppyfocus`
  - Hotplug/rearrangement support (`wlr-randr` / `wdisplays` / `kanshi`) that shifts windows & zoom pan when output layout positions change
- **Adaptive built-in status bar**:
  - Status modules shown on all monitors (`barstatusallmons = 1`) with global workspace indicators
  - Automatically expands bar width per monitor (up to monitor width) so modules never overlap on narrower 4:3 / 5:4 screens, and drops trailing modules gracefully if needed
  - Live CPU sparkline graph and clickable theme toggle (`◐`) with per-monitor hitboxes
- **Dynamic live theming (`SIGUSR1`)**:
  - Reads palette from `~/.cache/lilith_colors` and live-updates bar colors, spawn region color, and **all open window borders** without restarting the session
- **Canvas fullscreen & maximize modes**:
  - `Win + F` — real fullscreen (`LyrFS` + black backdrop, pan/zoom locked, stays pinned to its monitor)
  - `Win + Alt + F` — true fake fullscreen (sends `FULLSCREEN` state at current window size so Firefox/YouTube/mpv fill the window while staying on the canvas)
  - `Win + Alt + Space` — toggle 95% working-area size centered on the monitor (respects the status bar)
- **Stability & performance optimizations**:
  - Fixed XDG popup use-after-free crash (`popup->events.destroy` + cleanup in `destroynotify`)
  - Key-release suppression for compositor hotkeys (prevents `Win + Space` from leaking `Space` to Firefox/YouTube) and one-shot toggle repeat protection
  - `wlr_scene_output_commit()`, subsurface zoom sync without redundant damage, throttled/commit-synced interactive resize, lower wallpaper RAM cap (`WP_MAXSIDE 2048`), and `-O2 -march=core2` build flags (fast on Ryzen and compatible down to Intel Pentium T4300 / GM45)

## Building

### Chimera Linux

```sh
doas apk add clang gmake pkgconf wayland-devel wayland-protocols wlroots0.20-devel \
  libinput-devel libxkbcommon-devel libdrm-devel fcft-devel pixman-devel \
  xwayland libxcb-devel xcb-util-wm-devel
```

### Arch-based (Arch, EndeavourOS, CachyOS, Artix)

```sh
sudo pacman -S --needed base-devel wayland wayland-protocols wlroots0.20 \
  libinput libxkbcommon libdrm fcft pixman xorg-xwayland libxcb xcb-util-wm
```

> If your Arch mirror provides `wlroots` under a different pkg-config name (check `pkg-config --list-all | grep wlroots`), update `wlroots-0.20` in `config.mk` accordingly.

### Build and install

```sh
git clone https://github.com/Shnyagotron/lilith ~/src/lilith
cd ~/src/lilith
make clean && make
doas make install   # or: sudo make install
```

### Runtime / Rice Apps (used by default keybindings & scripts)

- **Chimera Linux** (`main` + `user` repo):
  ```sh
  doas apk add chimera-repo-user && doas apk update
  doas apk add foot yazi wmenu swayimg mpv ffmpeg python \
    grim slurp wf-recorder wl-clipboard cliphist \
    mpd rmpc btop wireplumber brightnessctl \
    xdg-desktop-portal xdg-desktop-portal-wlr \
    wlr-randr kanshi wdisplays libva-utils \
    fonts-nerd-symbols-only fonts-font-awesome-otf \
    firefox
  ```
  *(Optional / built from source on Chimera: `mpvpaper`, `xdg-desktop-portal-termfilechooser`, `tty-clock`; Telegram via Flatpak `org.telegram.desktop`.)*
- **Arch-based** (official repos + AUR):
  ```sh
  sudo pacman -S --needed foot yazi wmenu swayimg mpv ffmpeg python \
    grim slurp wf-recorder wl-clipboard cliphist \
    mpd rmpc btop wireplumber brightnessctl \
    xdg-desktop-portal xdg-desktop-portal-wlr \
    wlr-randr kanshi wdisplays libva-utils \
    ttf-nerd-fonts-symbols otf-font-awesome \
    firefox telegram-desktop
  yay -S --needed mpvpaper xdg-desktop-portal-termfilechooser tty-clock
  ```

On startup, `run()` automatically executes `~/.local/bin/lilith-autostart` (provided in [lilith-dotfiles](https://github.com/Shnyagotron/lilith-dotfiles)).

## Configuration

All settings are compile-time in `config.h` and `config/`:

- `config/config_appearance.h` — borders, colors, wallpaper, spawn region
- `config/config_animation.h` — tag/open/close/zoom/canvas animations, inertia
- `config/config_bar.h` — status bar layout, modules, fonts, colors
- `config/config_input.h` — keyboard layouts (`us`, `ua`), touchpad, tablet
- `config/config_keys.h` — commands and key/mouse bindings

After editing any header, rebuild and reinstall:

```sh
cd ~/src/lilith && make clean && make && doas make install
```

## Keybindings (Highlights)

| Shortcut | Action |
| --- | --- |
| `Win + T` / `RMB` on canvas | Terminal (`foot`) |
| `Win + R` | Launcher (`wmenu-theme --run`) |
| `Win + W` | Firefox |
| `Win + V` | Clipboard history (`clip-pick`) |
| `Win + Q` | Close focused window |
| `Win + F` | Real fullscreen |
| `Win + Alt + F` | Fake fullscreen (on canvas) |
| `Win + Space` | Center & zoom to focused window |
| `Win + Alt + Space` | Toggle 95% working-area size |
| `Win + Tab` | Focus next window & center/zoom |
| `Win + Z` | Zoom to fit windows on current monitor |
| `Win + = / -` or `Win + Scroll` | Zoom in / out |
| `LMB` drag on canvas / `Win + LMB` | Pan canvas |
| `Win + Shift + LMB / RMB` | Move / resize window |
| `Win + 1..9` | Switch shared workspace across all monitors |
| `Win + Alt + 1..9` | Focus monitor N (left-to-right) |
| `Win + Alt + Shift + 1..9` | Move window to monitor N |
| `Win + , / .` | Focus left / right monitor |
| `Win + Shift + W` | Wallpaper picker (`wallpick`) |
| `Print` / `Win + Shift + S` | Screenshot (full / area) |
| `Win + Shift + R` / `Win + Alt + R` | Screen recording (monitor / area) |
| `Win + B` | Toggle bar |
| `Win + Shift + Q` | Quit compositor |

## Credits

Forked from [ohto121/lilith](https://github.com/ohto121/lilith), built on top of `dwl`, `sway`, and `wlroots` (see `LICENSE*` files).
