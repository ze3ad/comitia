---
title: Status Bar
description: Configure comitia-bar and Waybar for comitia.
---

## Recommended: comitia-bar

We recommend [comitia-bar](), a dedicated status bar for comitia built on `wlr-layer-shell`. It integrates directly with comitia over IPC, so it stays in sync with your tags, layouts and windows. It ships with built-in modules for workspaces, layout, window title, keymode, keyboard layout, CPU/memory, brightness, volume, clock, network, battery, system tray, and user-defined `custom/<name>` modules.

### Installation

On Arch Linux, install the AUR package [`comitia-bar-git`](https://aur.archlinux.org/packages/comitia-bar-git):

```sh

```

Or build from source:

```sh
# git clone 
cd comitia-bar
meson setup build -Dprefix=/usr
ninja -C build
sudo ninja -C build install
```

### Usage

Start `comitia-bar` in your comitia configuration:

```ini
exec_once=comitia-bar
```

It reads its configuration from `$MANGOBAR_CONFIG` or `~/.config/comitia-bar/config.jsonc`, and its styling from `~/.config/comitia-bar/style.css`. See the [comitia-bar repository]() for a complete reference and example configuration.

---

## Waybar Module Configuration

### `config.jsonc`

Add the following to your Waybar configuration:

```jsonc
{
  "modules-left": [
    "comitia/workspaces",
    "comitia/layout",
    "comitia/window"
  ],
  "modules-right": [
    "comitia/language",
    "comitia/keymode",
  ],
  "comitia/workspaces": {
      "format": "{icon}",
      "hide-empty": true,
      "on-click": "activate",
      "on-click-right": "toggle",
      "overview-label": "OVERVIEW",
  },
  "comitia/keymode": {
  	"format": "{}",
  	// "format-default": " Default",
    // "format-test": " Test",
  },
  "comitia/window": {
    "format": "{}",
	  "icon-size": 20
  },
  "comitia/layout": {
      "format": "{}",
      // "format-S": "Scroller",
      // "format-T": "Tile",
  },
  "comitia/language": {
  "format": "{short}",
  },
}
```

## Styling Example

You can style the tags using standard CSS in `style.css`.

### `style.css`

```css
#workspaces {
  border-color: #c9b890;
  background: rgba(40, 40, 40, 0.76);
}

#workspaces button {
  background: none;
  color: #ddca9e;
}

#workspaces button.hidden {
  color: #9e906f;
  background-color: transparent;
}

#workspaces button.visible {
  color: #ddca9e;
}

#workspaces button:hover {
  color: #d79921;
}

#workspaces button.active {
  background-color: #ddca9e;
  color: #282828;
}

#workspaces button.urgent {
  background-color: #ef5e5e;
  color: #282828;
}

#workspaces button.overview {
  background-color: #ef5e5e;
  color: #282828;
}

#window {
  background-color: #CA9297;
  color: #282828;
}

window#waybar.empty #window {
    background: none;
    margin: 0px;
    padding: 0px;
}

#layout {
  background-color: #CA9297;
  color: #282828;
}

#language {
  background-color: #CA9297;
  color: #282828;
}

#keymode {
  background-color: #CA9297;
  color: #282828;
}

```

## Complete Configuration Example

> **Tip:** You can find a complete Waybar configuration for comitia at [waybar-config]().
