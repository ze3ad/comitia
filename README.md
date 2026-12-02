<div align="center">

# COMITIA

### A Wayland compositor for people who want their desktop to behave like physics, not paperwork.

**Fast. Configurable. Animated. Scriptable. Hackable. Purple-optional but spiritually encouraged.**

[![License: AGPL-3.0](https://img.shields.io/badge/license-AGPL--3.0-c084fc?style=for-the-badge&labelColor=140c1e)](./LICENSE)
[![Wayland](https://img.shields.io/badge/Wayland-native-7c3aed?style=for-the-badge&labelColor=140c1e)](https://wayland.freedesktop.org/)
[![wlroots](https://img.shields.io/badge/wlroots-0.20-8b5cf6?style=for-the-badge&labelColor=140c1e)](https://gitlab.freedesktop.org/wlroots/wlroots)
[![scenefx](https://img.shields.io/badge/scenefx-0.5-a855f7?style=for-the-badge&labelColor=140c1e)](https://github.com/wlrfx/scenefx)
[![C](https://img.shields.io/badge/language-C-d8b4fe?style=for-the-badge&labelColor=140c1e)](#source-map)
[![Build](https://img.shields.io/badge/build-meson%20%2B%20ninja-9333ea?style=for-the-badge&labelColor=140c1e)](#build)

<br/>

> *Comitia* (Latin): an assembly, a gathering.  
> In practice: a place where windows, tags, monitors, animations, and bad ideas all get organized into something usable.

</div>

---

## Table of Contents

- [The 4D Pitch](#the-4d-pitch)
- [What Comitia Is](#what-comitia-is)
- [Feature Matrix](#feature-matrix)
- [Quick Start](#quick-start)
- [Install](#install)
- [Build From Source](#build-from-source)
- [Configuration](#configuration)
- [Layouts](#layouts)
- [Float Layout: Draw-a-Terminal](#float-layout-draw-a-terminal)
- [Custom Layouts](#custom-layouts)
- [Keybinds](#keybinds)
- [IPC / Automation](#ipc--automation)
- [Visuals & Motion](#visuals--motion)
- [Rules, Tags, Monitors, Workflow](#rules-tags-monitors-workflow)
- [Source Map](#source-map)
- [Troubleshooting](#troubleshooting)
- [Contributing](#contributing)
- [License](#license)

---

## The 4D Pitch

Most READMEs describe software in 2D: features and install steps. Comitia deserves more dimensions.

| Dimension | In Comitia | What it means |
|---|---|---|
| **X - Space** | Layouts, zones, monitors, gaps, geometry | Where windows live. |
| **Y - Depth** | Layers, borders, blur, shadows, opacity, overview | How the desktop feels. |
| **Z - Time** | Animations, hot reload, live IPC watches, tag transitions | How state changes over time. |
| **W - Intent** | Config, rules, keybinds, scripts, custom layouts | How *you* bend the compositor to your workflow. |

```text
                         W: intent / config / rules
                                  ^
                                  |
                                  |        .----------------------.
                                  |       /  overview / effects    /|
                                  |      /-----------------------/ |
                                  |      |  tags   monitors      | |
                                  |      |    [win]   [win]      | /
                                  |      | [win]        [win]    |/
                                  +-------------------------------> X: spatial layout
                                 /
                                /
                               v
                        Y: visual depth

            time flows through everything: animations, reloads, IPC, motion -> Z
```

Is this physically rigorous? No. Is it a better mental model than "another tiling WM"? Absolutely.

---

## What Comitia Is

**Comitia** is a keyboard-driven **Wayland compositor** built in C on top of **wlroots 0.20** and **scenefx 0.5**.

It aims for a sharp balance:

- **Lightweight core** - C, wlroots, no giant runtime circus.
- **Modern desktop behavior** - animations, effects, overview, rules, layer shell, XWayland.
- **Real configurability** - TOML/conf config, hot reload, key/mouse/axis binds, per-tag behavior.
- **Hackable workflow** - IPC via `smsg`, notifications/helper tooling via `snag`, custom layouts, scriptable setup.

Comitia is not trying to be a desktop environment. It is trying to be the compositing engine your desktop environment wishes it had the confidence to become.

---

## Feature Matrix

| Area | Capabilities | Why it matters |
|---|---|---|
| **Layouts** | `tile`, `scroller`, `grid`, `monocle`, `deck`, `center_tile`, `right_tile`, vertical variants, `dwindle`, `fair`, `vertical_fair`, `float`, `overview` | Different work needs different spatial logic. |
| **Custom Layouts** | Zone-based layouts in TOML, `main`, `overflow="last"`, hot-reloadable | Build layouts for your monitor, not someone else's. |
| **Config** | TOML/conf, sub-configs, env vars, variables, validation, hot reload | Change behavior without rebuilding your life. |
| **Effects** | Borders, radius, shadows, blur, opacity, dim, layer effects | A compositor can be functional *and* look intentional. |
| **Animation** | Open/close/move/tag/focus curves, fade, layer animations, overview animations | Motion gives state changes context. |
| **Input** | Keyboard, mouse, axis, gestures, trackpad, per-device config, keymodes | Your input devices are first-class citizens. |
| **Window Management** | Tags, rules, scratchpad, swallow, minimize/maximize/fullscreen, global/overlay states | The boring essentials, done properly. |
| **Wayland Protocols** | Layer shell, XWayland, portals/session integration, input method support | Plays nicely with the real Wayland ecosystem. |
| **IPC** | `smsg` get/watch/dispatch, monitor/tag/client/layout streams | Bars, scripts, widgets, automations - all welcome. |
| **Install/Session** | Cross-distro installer, init detection, DM session desktop entry | Less yak-shaving, more desktop. |

---

## Quick Start

```bash
git clone https://github.com/ze3ad/comitia.git
cd comitia
./install.sh
```

Then log into the **Comitia** Wayland session from your display manager, or run it from a properly set up TTY/session.

Want to just test a local build?

```bash
meson setup build
ninja -C build
./build/comitia -c assets/config.toml
```

---

## Install

### The easy path

```bash
./install.sh
```

### Installer options

```bash
./install.sh --help
./install.sh --prefix /usr/local
./install.sh --no-deps      # skip dependency installation
./install.sh --build-only   # build but do not install
```

### What the installer does

1. Detects distro from `/etc/os-release` (with `ID_LIKE` fallback).
2. Installs dependencies for recognized distros.
3. Builds with Meson + Ninja.
4. Installs binaries, session files, config assets, man pages.
5. Detects init system and installs the appropriate session behavior.

### Recognized distro families

| Family | Package manager |
|---|---|
| Arch / Artix / EndeavourOS / Manjaro | `pacman` |
| Gentoo | `emerge` |
| Debian / Ubuntu / Linux Mint / Pop!_OS | `apt` |
| Fedora | `dnf` |
| Void Linux | `xbps` |
| openSUSE | `zypper` |
| Alpine | `apk` |

If your distro isn't recognized, install dependencies manually and run:

```bash
./install.sh --no-deps
```

---

## Build From Source

### Dependencies

Core build/runtime stack:

- `wlroots-0.20`
- `scenefx-0.5`
- `wayland`, `wayland-protocols`
- `libinput` >= 1.27.1
- `libxkbcommon`
- `pixman`
- `pango`, `cairo`
- `libdrm`, `libdisplay-info`, `libliftoff`
- `libpcre2-8`
- `cJSON`
- `hwdata`
- `meson`, `ninja`, `pkg-config`, C compiler

Optional / environment-dependent:

- XWayland deps (`xcb`, `xcb-icccm`, `xcb-randr`) when enabled
- seat/session stack (`seatd`, elogind/logind) depending on distro/init

### Build

```bash
meson setup build --prefix=/usr/local
ninja -C build
sudo ninja -C build install
```

### Useful build options

```bash
meson configure build
```

Notable options from `meson_options.txt` may include XWayland/ASAN toggles depending on the tree; check the file for the authoritative list.

---

## Configuration

Comitia reads config in this order:

1. `-c /path/to/config.toml` or `.conf`
2. `~/.config/comitia/config.toml`
3. `~/.config/comitia/config.conf`
4. `/etc/comitia/config.toml`
5. `/etc/comitia/config.conf`

### Bootstrap

```bash
mkdir -p ~/.config/comitia
cp assets/config.toml ~/.config/comitia/config.toml
```

### Hot reload

Edit config, save, reload. Comitia supports live config reload (default bind: `Super+Shift+R`).

### Minimal example

```toml
[global]
borderpx = 2
gappih = 8
gappiv = 8
gappoh = 10
gappov = 10
animations = 1
animation_type_open = "slide"
animation_type_close = "slide"

[bind.default]
"Super+Return" = "spawn,kitty"
"Super+Space" = "switch_layout"
"Super+Shift+R" = "reload_config"
```

### Config superpowers

- **Sub-configs**: `source=` / `source_optional=` for splitting config.
- **Variables**: define once, reuse across config.
- **Environment vars**: set runtime env from config.
- **Validation**: check config before launching.
- **Per-rule behavior**: window rules, tag rules, monitor rules, device rules.

See `docs/configuration/` for the deep dive.

---

## Layouts

Comitia ships with a layout roster that covers both classic tiling and more opinionated workflows.

| Symbol | Name | Vibe | Best for |
|---:|---|---|---|
| `T` | `tile` | classic master/stack | general productivity |
| `S` | `scroller` | horizontal strip | ultrawide / PaperWM-like flow |
| `G` | `grid` | balanced cells | many equal windows |
| `M` | `monocle` | one window, full focus | deep work |
| `K` | `deck` | master + stacked deck | browsing/reference |
| `CT` | `center_tile` | center master | writing/coding with side context |
| `RT` | `right_tile` | master on right | flipped tile workflows |
| `VS` | `vertical_scroller` | vertical strip | tall monitor workflows |
| `VT` | `vertical_tile` | vertical master/stack | portrait-ish setups |
| `VG` | `vertical_grid` | vertical grid | dense terminal layouts |
| `VK` | `vertical_deck` | vertical deck | stacked vertical context |
| `DW` | `dwindle` | recursive splits | dynamic organic tiling |
| `F` | `fair` | evenly distributed | "just share the space" |
| `VF` | `vertical_fair` | fair, vertical | same, but tall |
| `FL` | `float` | free placement | manual layout / visual spawning |

### Layout commands

```toml
"Super+Space" = "switch_layout"
"Super+T" = "setlayout,tile"
"Super+S" = "setlayout,scroller"
"Super+F" = "setlayout,float"
```

Use `circle_layout` to control which layouts `switch_layout` cycles through.

---

## Float Layout: Draw-a-Terminal

This is the fun one.

In **`float` layout**, right-click and drag on empty desktop space to draw a rectangle. On release, Comitia spawns a `kitty` terminal sized and placed to that region.

```text
+------------------------------------------------------+
|                                                      |
|      click-drag on empty space                       |
|          +---------------------------+               |
|          |                           |               |
|          |   kitty spawns here       |               |
|          |   at this size/position   |               |
|          +---------------------------+               |
|                                                      |
+------------------------------------------------------+
```

Why it's cool:

- fast spatial intent: "put a terminal *there*"
- no manual resize dance
- pairs beautifully with float layout for scratch/workbench workflows

> Current behavior is intentionally simple: it spawns `kitty`. If you want it configurable (command, min size, visual style), that's a great next patch.

---

## Custom Layouts

Define your own zone-based layouts directly in config.

```toml
[[custom_layout]]
name = "ultrawide"
symbol = "UW"
overflow = "last"

[[custom_layout.zones]]
x = 0.0
y = 0.0
w = 0.25
h = 1.0

[[custom_layout.zones]]
x = 0.25
y = 0.0
w = 0.50
h = 1.0
main = true

[[custom_layout.zones]]
x = 0.75
y = 0.0
w = 0.25
h = 1.0
```

Use it:

```toml
circle_layout = ["tile", "ultrawide", "scroller", "grid"]
"Super+U" = "setlayout,ultrawide"
```

### Custom layout rules

- Zones use relative coordinates/sizes in `0.0..1.0`.
- `main = true` marks primary zone intent.
- `overflow = "last"` puts extra windows into the last zone.
- Hot reload applies layout changes.

---

## Keybinds

Default binds are intentionally usable out of the box. Change them freely.

| Key | Action |
|---|---|
| `Super+Return` | Spawn terminal (`kitty`) |
| `Super+D` | Launcher (`rofi -show drun`) |
| `Super+Q` | Kill focused client |
| `Super+Shift+R` | Reload config |
| `Super+Shift+E` | Quit Comitia |
| `Super+Left/Right/Up/Down` | Focus direction |
| `Super+J / K` | Focus stack next/prev |
| `Super+Shift+Arrows` | Exchange/move client |
| `Super+Ctrl+Arrows` | Resize |
| `Super+Space` | Switch layout |
| `Super+F` | Toggle fullscreen |
| `Super+Shift+F` | Toggle floating |
| `Super+A` | Toggle maximize |
| `Super+M` | Minimize |
| `Super+Shift+M` | Restore minimized |
| `Super+G` | Toggle global |
| `Super+O` | Toggle overview |
| `Super+Equal / Minus` | Gaps +/- |
| `Super+Shift+G` | Toggle gaps |
| `Super+1..9` | View tag |
| `Super+Shift+1..9` | Move client to tag |
| `Super+Comma / Period` | Focus monitor left/right |
| `Super+Shift+Comma / Period` | Send client to monitor |

Full defaults: [`assets/config.toml`](./assets/config.toml)

---

## IPC / Automation

Comitia exposes compositor state and commands through IPC tooling.

### `smsg`

`smsg` is the CLI bridge into Comitia.

```bash
smsg get version
smsg get tags HDMI-A-1
smsg get layouts
smsg get focusing-client
smsg dispatch setlayout,float
smsg dispatch togglefloating
```

Watch streams for live UIs/scripts:

```bash
smsg watch tags HDMI-A-1
smsg watch all-monitors
smsg watch focusing-client
```

This is ideal for status bars, custom widgets, scripts, and debugging.

### `snag`

`snag` is a layer-shell helper for on-screen messages/notifications.

```bash
snag -m "Comitia is alive" -t info
snag -m "Build failed" -t error
```

---

## Visuals & Motion

Comitia uses **scenefx** to make Wayland effects practical without turning your config into a shader thesis.

### Visual knobs

- border size/color/focus color
- corner radius
- shadows (size, blur, offset, color)
- blur (passes, radius, noise, brightness, contrast, saturation)
- opacity (focused/unfocused)
- dimming

### Motion knobs

- animation enable/disable
- open/close/move/tag/focus durations
- animation curves
- fade in/out
- layer animations
- overview/workspace overview animation tuning

```toml
animations = 1
animation_type_open = "slide"
animation_type_close = "slide"
animation_duration_open = 400
animation_duration_close = 800
animation_curve_open = [0.46, 1.0, 0.29, 1]
```

The goal: motion should explain state changes, not steal your framerate's lunch money.

---

## Rules, Tags, Monitors, Workflow

### Tags

Comitia uses a tag model (dwl-style), not classic workspaces. Tags are flexible: windows can be assigned/viewed with powerful rules and binds.

### Rules

- **Window rules**: match app/title/role and set behavior (float, tag, monitor, opacity, etc.).
- **Tag rules**: per-tag layout/defaults.
- **Monitor rules**: resolution, scale, position, refresh, VRR/HDR-related options where supported.

### Workflow features

- scratchpads (named/Sway-like patterns)
- overview
- global/overlay window behavior
- swallow/minimize/maximize/fullscreen
- gaps and smart gaps
- hot reload

---

## Source Map

```text
.
|-- assets/        # default config, desktop/session files, icons
|-- docs/          # user/dev docs
|-- include/       # public/internal headers
|-- protocols/     # Wayland protocol XML
|-- smsg/          # IPC CLI
|-- snag/          # layer-shell helper
|-- src/           # compositor source
|   |-- animation/ # animation engine
|   |-- config/    # config parsing/loading
|   |-- dispatch/  # keybind/command dispatch
|   |-- input/     # keyboard/pointer/trackpad/gestures
|   |-- ipc/       # IPC server/handlers
|   |-- layout/    # layout implementations
|   |-- manage/    # client/monitor/layer management
|   `-- ...        
|-- install.sh     # cross-distro installer
`-- meson.build
```

Good entry points:

- `src/dispatch/bind.c` - command/bind dispatch
- `src/layout/arrange.c` - layout registration/arrange flow
- `src/input/keyboard.c` - key handling/bind matching
- `src/ipc/ipc.c` - IPC queries/watch streams
- `assets/config.toml` - default config

---

## Troubleshooting

<details>
<summary><b>It won't build</b></summary>

Check `wlroots-0.20` and `scenefx-0.5` first. Then run:

```bash
./install.sh
```

or install deps manually and build with:

```bash
meson setup build
ninja -C build
```

</details>

<details>
<summary><b>Config changes do nothing</b></summary>

- Make sure you're editing the config Comitia actually loads.
- Run with explicit config: `comitia -c ~/.config/comitia/config.toml`.
- Check logs for parse errors.
- Hit `Super+Shift+R` for reload.

</details>

<details>
<summary><b>Terminal/launcher keybind does nothing</b></summary>

Defaults assume `kitty` and `rofi`. Change them:

```toml
"Super+Return" = "spawn,foot"
"Super+D" = "spawn,fuzzel"
```

</details>

<details>
<summary><b>No session in display manager</b></summary>

Verify `comitia.desktop` is installed in `share/wayland-sessions/` under your prefix. For `/usr/local`, that's usually `/usr/local/share/wayland-sessions/comitia.desktop`.

</details>

<details>
<summary><b>Something weird on non-systemd</b></summary>

Confirm seat/session services for your init (`seatd`, elogind/dbus as needed). Comitia's installer handles session file behavior, but your system still needs a working Wayland seat stack.

</details>

---

## Contributing

Bring fixes, features, docs, repros, and weird layout ideas.

- Keep PRs focused.
- Match existing C style and project layout.
- Build before pushing: `meson setup build && ninja -C build`.
- Update docs/config examples when behavior changes.
- Don't commit secrets, generated build junk, or machine-specific garbage.

Useful commands:

```bash
meson setup build
ninja -C build
./build/comitia -c assets/config.toml
```

---

## License

**AGPL-3.0**. See [`LICENSE`](./LICENSE).

Comitia stands on the work of the Wayland ecosystem: wlroots, scenefx, dwl/mangowc lineage, and related projects. Upstream notices in source remain in effect where applicable.

---

<div align="center">

### COMITIA

*Assemble windows. Disassemble chaos. Reload config. Repeat.*

</div>
