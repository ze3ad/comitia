<div align="center">

# COMITIA 

### *the wayland compositor that woke up and chose violence (against boring desktops)*

**A GAJILLION ZAPHAILLION percent more compositor than you asked for.**  
Fast. Sharp. Hackable. Purple-capable. Aggressively tiling. Suspiciously alive.

[![License: AGPL-3.0-or-later](https://img.shields.io/badge/license-AGPL--3.0--or--later-c084fc?style=for-the-badge&labelColor=140c1e)](./LICENSE)
[![Wayland Native](https://img.shields.io/badge/Wayland-native-7c3aed?style=for-the-badge&labelColor=140c1e)](https://wayland.freedesktop.org/)
[![wlroots 0.20](https://img.shields.io/badge/wlroots-0.20-8b5cf6?style=for-the-badge&labelColor=140c1e)](https://gitlab.freedesktop.org/wlroots/wlroots)
[![scenefx](https://img.shields.io/badge/scenefx-effects-a855f7?style=for-the-badge&labelColor=140c1e)](https://github.com/wlrfx/scenefx)
[![Written in C](https://img.shields.io/badge/language-C-d8b4fe?style=for-the-badge&labelColor=140c1e)](#)

<br/>

<i>Comitia (Latin): an assembly. A gathering. A place where windows get their life together.</i>

</div>

---

## WHAT IS THIS THING

**Comitia** is a keyboard-driven Wayland compositor built on **wlroots 0.20** + **scenefx**. It's for people who want their desktop to feel like a precision instrument, a neon spaceship, and a well-behaved Unix citizen all at once.

It has tiling. It has animations. It has hot reload. It has custom zone layouts. It has IPC. It has a float layout that lets you drag-spawn a terminal like you're drawing a portal to productivity.

It does **not** ask for permission before being cool.

---

## FEATURE DUMP (MAXIMUM VOLUME)

| Domain | The Good Stuff |
|---|---|
| **Layouts** | `tile`, `scroller`, `grid`, `monocle`, `deck`, `center_tile`, `right_tile`, vertical variants, `dwindle`, `fair`, `vertical_fair`, **`float`**, `overview` |
| **Custom Layouts** | Define your own zone-based layouts in TOML. Yes, your weird ultrawide fever dream is valid. |
| **Config** | TOML config with hot reload on save. Change it, save it, watch it happen. |
| **Effects** | scenefx borders, shadows, blur, opacity, fade/slide/zoom-ish animation curves, layer animations |
| **Workflow** | Tags, rules, scratchpad, overview, global windows, gaps, monitor rules, mouse/keyboard/axis binds |
| **Wayland** | Native Wayland compositor, layer-shell support, XWayland support, portals/session files |
| **IPC / Tools** | `smsg` for queries/dispatch/watch streams, `snag` for layer-shell notifications/messages |
| **Input** | Keyboard, pointer, trackpad, gestures, per-device config, keymodes |
| **Install** | Cross-distro `install.sh` with distro detection, init detection, deps/build/install flow |

---

## QUICK INSTALL (THE NORMAL PERSON PATH)

```bash
git clone https://github.com/ze3ad/comitia.git
cd comitia
./install.sh
```

The installer tries to be smart so you can be lazy:

- detects distro via `/etc/os-release` (+ `ID_LIKE` fallback)
- installs dependencies for recognized distros
- builds with Meson + Ninja
- installs Comitia
- detects init system (systemd/OpenRC/runit/s6/dinit/sysvinit)
- installs the right session desktop behavior

### Installer flags

```bash
./install.sh --help
./install.sh --prefix /usr/local
./install.sh --no-deps      # you handle deps, you absolute legend
./install.sh --build-only   # compile only, no install
```

### Recognized distro families

| Family | Manager |
|---|---|
| Arch / Artix / EndeavourOS / Manjaro | `pacman` |
| Gentoo | `emerge` |
| Debian / Ubuntu / Mint / Pop!_OS | `apt` |
| Fedora | `dnf` |
| Void | `xbps` |
| openSUSE | `zypper` |
| Alpine | `apk` |

> Unrecognized distro? Use `./install.sh --no-deps` after installing the deps below.

---

## MANUAL BUILD (THE "I KNOW WHAT I'M DOING" PATH)

```bash
meson setup build --prefix=/usr/local
ninja -C build
sudo ninja -C build install
```

Test run:

```bash
./build/comitia -c assets/config.toml
```

---

## DEPENDENCIES

Core stack:

- `wlroots-0.20`
- `scenefx-0.5`
- `wayland` / `wayland-protocols`
- `libinput`, `libxkbcommon`
- `pixman`, `pango`, `cairo`
- `libdrm`, `libdisplay-info`, `libliftoff`
- `pcre2`, `cJSON`, `hwdata`
- `meson`, `ninja`, `pkg-config`, a C compiler
- seat/session bits as your distro expects (`seatd`, elogind, etc.)

Exact package names vary by distro. `install.sh` has the known-good mappings.

---

## CONFIG

Comitia looks for config in this order:

1. `-c /path/to/config.toml`
2. `~/.config/comitia/config.toml`
3. `~/.config/comitia/config.conf`
4. `/etc/comitia/config.toml`
5. `/etc/comitia/config.conf`

Bootstrap:

```bash
mkdir -p ~/.config/comitia
cp assets/config.toml ~/.config/comitia/config.toml
```

Edit. Save. Hot reload does its thing. If something breaks, check logs and your TOML.

---

## DEFAULT KEYBINDS (SANITY INCLUDED)

> Your local config may differ. This is the repo default vibe from `assets/config.toml`.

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

Full source of truth: [`assets/config.toml`](./assets/config.toml)

---

## LAYOUTS

Built-in layout roster:

| Symbol | Name | Personality |
|---:|---|---|
| `T` | `tile` | classic, dependable, gets work done |
| `S` | `scroller` | sideways brain energy |
| `G` | `grid` | equal-opportunity rectangles |
| `M` | `monocle` | one window, main character syndrome |
| `K` | `deck` | stacked cards, tidy chaos |
| `CT` | `center_tile` | center stage |
| `RT` | `right_tile` | tile, but make it right |
| `VS` | `vertical_scroller` | scroll, but tall |
| `VT` | `vertical_tile` | tile, but tall |
| `VG` | `vertical_grid` | grid, but tall |
| `VK` | `vertical_deck` | deck, but tall |
| `DW` | `dwindle` | recursive rectangle wizardry |
| `F` | `fair` | democracy for windows |
| `VF` | `vertical_fair` | tall democracy |
| `FL` | `float` | freedom mode; windows float, vibes immaculate |

### Float layout bonus move

In **`float` layout**, right-click drag on empty space to draw a spawn region, release to spawn a `kitty` sized/placed to that region. It's like drawing a window with your mouse. Dangerous power.

---

## CUSTOM LAYOUTS (MAKE YOUR OWN REALITY)

Define zone layouts in TOML:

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

Wire it up:

```toml
circle_layout = ["tile", "ultrawide", "scroller", "grid"]
# or
"Super+U" = "setlayout,ultrawide"
```

Rules (MVP): relative `0.0..1.0` zones, `main` marks intent, `overflow="last"` catches extras, hot reload applies.

---

## IPC / TOOLS

### `smsg`

Talk to the compositor. Ask it things. Watch things. Dispatch things.

```bash
smsg get tags HDMI-A-1
smsg watch tags HDMI-A-1
smsg dispatch setlayout,float
```

Good for bars/scripts/status widgets. The layout widget in a Waybar setup can watch tags live instead of polling like it's 2009.

### `snag`

Layer-shell message/notification helper.

```bash
snag -m "Comitia is alive" -t info
```

---

## REPO MAP

```text
.
 assets/        # default configs, desktop/session files, icons
 docs/          # docs
 include/       # headers
 protocols/     # Wayland protocol XML
 src/           # compositor source (C, spicy)
 smsg/          # IPC client
 snag/          # layer-shell helper
 install.sh     # cross-distro installer
 meson.build
```

---

## TROUBLESHOOTING

<details>
<summary><b>Build fails: missing wlroots/scenefx</b></summary>

Install deps for your distro, or let `./install.sh` handle it. Make sure `wlroots-0.20` and `scenefx-0.5` are present.

</details>

<details>
<summary><b>Config changes don't apply</b></summary>

Confirm which config file is loaded. Run with `-c /path/to/config.toml`. Check compositor logs for parse errors.

</details>

<details>
<summary><b>Super+Return / Super+D does nothing</b></summary>

Defaults assume `kitty` and `rofi`. Change them:

```toml
"Super+Return" = "spawn,foot"
"Super+D" = "spawn,fuzzel"
```

</details>

<details>
<summary><b>No Comitia session in display manager</b></summary>

Check `share/wayland-sessions/comitia.desktop` under your install prefix (`/usr/local/share/wayland-sessions/` by default).

</details>

<details>
<summary><b>Non-systemd session weirdness</b></summary>

Make sure seat/session environment is correct for your init stack (`seatd`/elogind/dbus as needed). The installer installs a plain session desktop entry for non-systemd setups.

</details>

---

## CONTRIBUTING

Bring patches. Bring bug reports. Bring cursed but reproducible layout ideas.

- Keep PRs focused.
- Match existing C style.
- Test build: `meson setup build && ninja -C build`.
- Don't commit secrets/generated junk/machine-specific trash.
- If you change behavior, update docs/config examples.

---

## LICENSE

**AGPL-3.0-or-later**. See [`LICENSE`](./LICENSE).

Built on the shoulders of wlroots/scenefx/Wayland ecosystem giants. Upstream notices in source remain in effect where applicable.

---

<div align="center">

### COMITIA: assemble windows. disassemble chaos.

*now go rice something irresponsibly purple.*

</div>
