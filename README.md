# Comitia

Comitia is a Wayland compositor for Linux, built in C with `wlroots` and `scenefx`. It focuses on fast tiling workflows, animations/effects, hot-reload TOML configuration, and custom layouts.

## Features

- **Wayland compositor**: wlroots 0.20 + scenefx, XWayland support.
- **Layouts**: tile, scroller, grid, monocle, deck, center/right tile, vertical variants, dwindle, fair, overview.
- **Custom layouts**: define declarative zone layouts in `config.toml`.
- **TOML config**: `~/.config/comitia/config.toml` with hot reload.
- **Effects/UX**: borders, gaps, animations, shadows/blur/scenefx integration, tags/workspaces, scratchpad, IPC/smsg tooling.

## Build

### Dependencies (Gentoo names)

```sh
sudo emerge -g gui-libs/wlroots gui-libs/scenefx dev-libs/cJSON dev-libs/libliftoff
```

You also need normal Wayland compositor deps: `wayland`, `libinput`, `xkbcommon`, `pixman`, `pango/cairo`, `libdrm`, `pkg-config`, `meson`, `ninja`, C compiler.

### Compile

```sh
meson setup build
ninja -C build
```

Run:

```sh
./build/comitia -c assets/config.toml
```

## Configuration

Default config lookup:

1. `-c /path/to/config.toml`
2. `~/.config/comitia/config.toml`
3. `~/.config/comitia/config.conf`
4. `/etc/comitia/config.toml`
5. `/etc/comitia/config.conf`

Start from:

```sh
mkdir -p ~/.config/comitia
cp assets/config.toml ~/.config/comitia/config.toml
```

## Default Keybinds

| Key | Action |
|---|---|
| `Super+Return` | Launch terminal (`kitty`) |
| `Super+D` | Launcher (`rofi -show drun`) |
| `Super+Q` | Close focused window |
| `Super+Shift+R` | Reload config |
| `Super+Shift+E` | Quit Comitia |
| `Super+Left/Right/Up/Down` | Focus direction |
| `Super+J/K` | Focus stack next/prev |
| `Super+Shift+Arrows` | Move/exchange client |
| `Super+Ctrl+Arrows` | Resize window |
| `Super+Space` | Switch layout |
| `Super+F` | Fullscreen |
| `Super+Shift+F` | Floating |
| `Super+A` | Maximize |
| `Super+1..9` | View tag |
| `Super+Shift+1..9` | Move window to tag |

See `assets/config.toml` for the full bind set.

## Custom Layouts

Define declarative zone layouts in `config.toml`:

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
circle_layout = ["tile", "ultrawide", "scroller"]
```

Or bind:

```toml
"Super+U" = "setlayout,ultrawide"
```

Zone fields are relative to the usable monitor area (`0.0..1.0`). MVP behavior: extra windows overflow into the last zone.

## License

Comitia is licensed under **GNU AGPL-3.0-or-later**. See [`LICENSE`](./LICENSE).

This project includes/derives from upstream wlroots/dwl/Mango ecosystem code paths; original copyright and license notices in source files apply where present.
