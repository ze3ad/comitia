<p align="center">
  <img src="assets/comitia.svg" alt="Comitia logo" width="120" />
</p>

<h1 align="center">Comitia</h1>

<p align="center">
  A fast, configurable Wayland compositor for Linux — tiling workflows, smooth animations, hot-reload config, and custom layouts.
</p>

<p align="center">
  <a href="./LICENSE"><img alt="License: AGPL-3.0-or-later" src="https://img.shields.io/badge/license-AGPL--3.0--or--later-blue.svg"></a>
  <img alt="Wayland" src="https://img.shields.io/badge/Wayland-native-4f46e5">
  <img alt="wlroots" src="https://img.shields.io/badge/wlroots-0.20-0ea5e9">
  <img alt="scenefx" src="https://img.shields.io/badge/scenefx-effects-8b5cf6">
  <img alt="Language" src="https://img.shields.io/badge/language-C-111827">
</p>

---

## Why Comitia?

Comitia is built for people who want a keyboard-driven Wayland desktop that feels sharp, looks good, and stays hackable. It keeps the low-level power of a C/wlroots compositor while giving you modern niceties: declarative config, live reload, scene effects, and layout control.

> **Comitia** (Latin): an assembly/gathering — fitting for a compositor that brings windows, workspaces, and workflows into order.

## Highlights

| Area | What you get |
|---|---|
| **Tiling** | Master/stack, scroller, grid, monocle, deck, center/right, vertical variants, dwindle, fair, overview |
| **Custom Layouts** | Define your own zone-based layouts in TOML |
| **Config** | Human-readable TOML, hot-reloaded on save |
| **Effects** | scenefx-powered borders, shadows, blur, opacity, animations |
| **Wayland-first** | wlroots 0.20 backend, XWayland support |
| **Workflow** | Tags, scratchpad, rules, IPC/smsg, keyboard/mouse/gesture bindings |
| **Install** | Cross-distro `install.sh` with OS + init detection |

## Quick Install

```bash
git clone https://github.com/ze3ad/comitia.git
cd comitia
./install.sh
```

That’s the happy path. The installer:

- detects your distro (`/etc/os-release`, with `ID_LIKE` fallback)
- installs dependencies for recognized distros
- builds with Meson/Ninja
- installs Comitia
- detects init system (systemd/OpenRC/runit/s6/dinit/sysvinit) and installs the right session desktop behavior

### Installer options

```bash
./install.sh --help
./install.sh --prefix /usr/local
./install.sh --no-deps        # if you manage deps yourself
./install.sh --build-only      # compile, don’t install
```

### Recognized distros

| Distro family | Package manager |
|---|---|
| Arch / Artix / EndeavourOS / Manjaro | `pacman` |
| Gentoo | `emerge` |
| Debian / Ubuntu / Linux Mint / Pop!_OS | `apt` |
| Fedora | `dnf` |
| Void | `xbps` |
| openSUSE | `zypper` |
| Alpine | `apk` |

Unrecognized distro? No drama: install dependencies manually and run `./install.sh --no-deps`.

## Manual Build

```bash
meson setup build --prefix=/usr/local
ninja -C build
sudo ninja -C build install
```

Run directly for testing:

```bash
./build/comitia -c assets/config.toml
```

## Dependencies

Core build/runtime stack:

- `wlroots-0.20`
- `scenefx-0.5`
- `wayland`, `wayland-protocols`
- `libinput`, `libxkbcommon`
- `pixman`, `pango`, `cairo`
- `libdrm`, `libdisplay-info`, `libliftoff`
- `seatd`/elogind integration as needed by your distro
- `pcre2`, `cJSON`, `hwdata`
- `meson`, `ninja`, `pkg-config`, C compiler

> Exact package names vary by distro — `install.sh` has the known-good mapping.

## Configuration

Comitia reads config in this order:

1. `-c /path/to/config.toml`
2. `~/.config/comitia/config.toml`
3. `~/.config/comitia/config.conf`
4. `/etc/comitia/config.toml`
5. `/etc/comitia/config.conf`

Get started:

```bash
mkdir -p ~/.config/comitia
cp assets/config.toml ~/.config/comitia/config.toml
```

Edit, save, and Comitia hot-reloads. No ritual sacrifice required.

## Default Keybinds

Comitia ships with sane, Super-key-first defaults.

| Key | Action |
|---|---|
| `Super+Return` | Terminal (`kitty`) |
| `Super+D` | App launcher (`rofi -show drun`) |
| `Super+Q` | Kill focused client |
| `Super+Shift+R` | Reload config |
| `Super+Shift+E` | Quit Comitia |
| `Super+Left/Right/Up/Down` | Focus by direction |
| `Super+J / Super+K` | Focus next/previous in stack |
| `Super+Shift+Arrows` | Move/exchange client |
| `Super+Ctrl+Arrows` | Resize client |
| `Super+Space` | Cycle layout |
| `Super+F` | Toggle fullscreen |
| `Super+Shift+F` | Toggle floating |
| `Super+A` | Toggle maximize |
| `Super+M` | Minimize |
| `Super+Shift+M` | Restore minimized |
| `Super+1..9` | Switch to tag |
| `Super+Shift+1..9` | Move client to tag |
| `Super+Comma/Period` | Focus monitor left/right |
| `Super+Shift+Comma/Period` | Send client to monitor left/right |

Full list: [`assets/config.toml`](./assets/config.toml).

## Custom Layouts

This is where Comitia gets spicy. Define your own zone layout directly in TOML.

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

Use it in your layout cycle:

```toml
circle_layout = ["tile", "ultrawide", "scroller", "grid"]
```

Or bind it directly:

```toml
"Super+U" = "setlayout,ultrawide"
```

### Custom layout rules (MVP)

- Zones use relative coordinates/sizes: `0.0..1.0` over the usable monitor area.
- `main = true` marks the primary zone intent.
- `overflow = "last"` stacks extra windows into the last zone.
- Hot reload applies layout changes after config save.

## Repo Layout

```text
.
├── assets/        # default config, desktop/session files, icons
├── docs/          # documentation
├── include/       # headers
├── protocols/     # Wayland protocol XML
├── src/           # compositor source
├── smsg/          # IPC client/tooling
├── snag/          # layer-shell helper
├── install.sh     # cross-distro installer
└── meson.build
```

## Session / Init Notes

- **systemd**: ships the normal desktop/session target setup.
- **non-systemd**: installer writes a plain Wayland session desktop entry so display managers can launch Comitia cleanly.

If you use a display manager, pick **Comitia** from the session list. If you run from TTY, make sure your seat/session environment is sane (`seatd`/elogind as your distro expects).

## Troubleshooting

<details>
<summary><b>Build fails with missing wlroots/scenefx</b></summary>

Install deps for your distro, or run `./install.sh` without `--no-deps`. Make sure `wlroots-0.20` and `scenefx-0.5` are available.

</details>

<details>
<summary><b>Config changes don’t apply</b></summary>

Check you’re editing the config Comitia actually loaded. Run with `-c /path/to/config.toml` to be explicit. Watch compositor logs for config parse errors.

</details>

<details>
<summary><b>App launcher/terminal keybind does nothing</b></summary>

Defaults use `kitty` and `rofi`. Change them in `config.toml`:

```toml
"Super+Return" = "spawn,foot"
"Super+D" = "spawn,fuzzel"
```

</details>

<details>
<summary><b>No session entry in display manager</b></summary>

Ensure install prefix has the desktop file in `share/wayland-sessions/comitia.desktop` (default `/usr/local/share/wayland-sessions/` or your chosen prefix).

</details>

## Contributing

PRs, issues, and sharp ideas welcome.

- Keep changes focused.
- Match existing C style.
- Test with `meson setup build && ninja -C build`.
- Don’t commit secrets, generated junk, or random machine files.

## License

**AGPL-3.0-or-later**. See [LICENSE](./LICENSE).

Comitia builds on wlroots and the broader Wayland compositor ecosystem. Where upstream notices apply in source, they remain in effect.
