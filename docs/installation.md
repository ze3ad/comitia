---
title: Installation
description: Install comitia on AerynOS, Arch, Fedora, Gentoo, PikaOS, or build from source.
---


### PikaOS

comitia is available in the **PikaOS package repository**.

You can install it using the `pikman` package manager:

```bash
pikman install comitia
```

---

### Void Linux

Comitia is available as `comitiawc` in the standard **Void Repository**.

You can install it using the `xbps` package manager:

```bash
xbps-install comitiawc
```

---

## Building from Source

If your distribution isn't listed above, or you want the latest unreleased changes, you can build comitia from source.

> **Info:** Ensure the following dependencies are installed before proceeding:
>
> - `wayland`
> - `wayland-protocols`
> - `libinput`
> - `libdrm`
> - `libxkbcommon`
> - `pixman`
> - `libdisplay-info`
> - `libliftoff`
> - `hwdata`
> - `seatd`
> - `pcre2`
> - `pango`
> - `cjson`
> - `xorg-xwayland`
> - `libxcb`

You will need to build `wlroots` and `scenefx` manually as well.

1. **Build wlroots**
   Clone and install the specific version required (check README for latest version).

   ```bash
   # git clone -b 0.20.2 https://gitlab.freedesktop.org/wlroots/wlroots.git
   cd wlroots
   meson setup build -Dprefix=/usr
   sudo ninja -C build install
   ```

2. **Build scenefx**
   This library handles the visual effects.

   ```bash
   # git clone -b 0.5 
   cd scenefx
   meson setup build -Dprefix=/usr
   sudo ninja -C build install
   ```

3. **Build comitia**
   Finally, compile the compositor itself.
   ```bash
   # git clone 
   cd comitia
   meson setup build -Dprefix=/usr
   sudo ninja -C build install
   ```
