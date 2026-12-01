#!/usr/bin/env bash
set -euo pipefail

PREFIX="${PREFIX:-/usr/local}"
RUN_DEPS=1
DO_BUILD=1
DO_INSTALL=1

usage() {
  cat <<'EOF'
Usage: ./install.sh [--prefix PATH] [--no-deps] [--build-only] [--no-install]
  --prefix PATH  Install prefix (default: /usr/local)
  --no-deps      Skip dependency installation
  --build-only   Build only; do not install
  --no-install   Alias for --build-only
EOF
}

log() { printf '\033[1;34m[comitia]\033[0m %s\n' "$*"; }
warn() { printf '\033[1;33m[warn]\033[0m %s\n' "$*"; }
die() { printf '\033[1;31m[err]\033[0m %s\n' "$*" >&2; exit 1; }

while [[ $# -gt 0 ]]; do
  case "$1" in
    --prefix) PREFIX="$2"; shift 2;;
    --prefix=*) PREFIX="${1#*=}"; shift;;
    --no-deps) RUN_DEPS=0; shift;;
    --build-only|--no-install) DO_INSTALL=0; shift;;
    -h|--help) usage; exit 0;;
    *) die "Unknown arg: $1";;
  esac
done

SUDO=""
if [[ ${EUID:-$(id -u)} -ne 0 ]]; then
  command -v sudo >/dev/null 2>&1 && SUDO="sudo" || die "Need root or sudo"
fi

detect_os() {
  . /etc/os-release
  OS_ID="${ID:-unknown}"
  OS_LIKE="${ID_LIKE:-}"
  log "Detected OS: ${PRETTY_NAME:-$OS_ID}"
}

has_cmd() { command -v "$1" >/dev/null 2>&1; }

install_deps() {
  [[ $RUN_DEPS -eq 1 ]] || { log "Skipping deps"; return; }
  case "$OS_ID" in
    arch|artix|endeavouros|manjaro)
      $SUDO pacman -S --needed --noconfirm base-devel meson ninja pkgconf wayland wlroots0.20 libinput libxkbcommon pixman pango cairo libdrm libdisplay-info libliftoff hwdata seatd pcre2 cjson scenefx wayland-protocols
      ;;
    gentoo)
      $SUDO emerge -g --noreplace dev-build/meson dev-build/ninja pkgconf dev-libs/wayland gui-libs/wlroots gui-libs/scenefx dev-libs/libinput x11-libs/libxkbcommon x11-libs/pixman x11-libs/pango x11-libs/cairo x11-libs/libdrm media-libs/libdisplay-info dev-libs/libliftoff sys-apps/hwdata sys-auth/seatd dev-libs/libpcre2 dev-libs/cJSON dev-libs/wayland-protocols
      ;;
    debian|ubuntu|linuxmint|pop)
      $SUDO apt-get update
      $SUDO apt-get install -y build-essential meson ninja-build pkg-config wayland-protocols libwayland-dev libwlroots-dev libscenefx-dev libinput-dev libxkbcommon-dev libpixman-1-dev libpango1.0-dev libcairo2-dev libdrm-dev libdisplay-info-dev libliftoff-dev hwdata libseat-dev libpcre2-dev libcjson-dev
      ;;
    fedora)
      $SUDO dnf install -y @development-tools meson ninja-build pkgconf-pkg-config wayland-devel wlroots-devel scenefx-devel libinput-devel libxkbcommon-devel pixman-devel pango-devel cairo-devel libdrm-devel libdisplay-info-devel libliftoff-devel hwdata seatd-devel pcre2-devel cjson-devel wayland-protocols-devel
      ;;
    void)
      $SUDO xbps-install -Sy base-devel meson ninja pkg-config wayland-devel wlroots0.20-devel scenefx-devel libinput-devel libxkbcommon-devel pixman-devel pango-devel cairo-devel libdrm-devel libdisplay-info-devel libliftoff-devel hwdata elogind-devel libpcre2-devel cJSON-devel wayland-protocols
      ;;
    opensuse*|suse*)
      $SUDO zypper install -y -t pattern devel_basis
      $SUDO zypper install -y meson ninja pkg-config wayland-devel wlroots-devel scenefx-devel libinput-devel libxkbcommon-devel libpixman-1-0-devel pango-devel cairo-devel libdrm-devel libdisplay-info-devel libliftoff-devel hwdata libseat-devel pcre2-devel libcjson-devel wayland-protocols-devel
      ;;
    alpine)
      $SUDO apk add build-base meson ninja pkgconf wayland-dev wlroots-dev scenefx-dev libinput-dev libxkbcommon-dev pixman-dev pango-dev cairo-dev libdrm-dev libdisplay-info-dev libliftoff-dev hwdata seatd-dev pcre2-dev cjson-dev wayland-protocols
      ;;
    *)
      if [[ "$OS_LIKE" == *arch* ]]; then OS_ID=arch; install_deps; return; fi
      if [[ "$OS_LIKE" == *debian* || "$OS_LIKE" == *ubuntu* ]]; then OS_ID=debian; install_deps; return; fi
      if [[ "$OS_LIKE" == *fedora* ]]; then OS_ID=fedora; install_deps; return; fi
      warn "Unrecognized OS '$OS_ID'. Install deps manually, then rerun with --no-deps."
      return
      ;;
  esac
}

detect_init() {
  INIT_SYSTEM="unknown"
  local pid1
  pid1="$(ps -p 1 -o comm= 2>/dev/null | tr -d ' ' || true)"
  case "$pid1" in
    systemd) INIT_SYSTEM="systemd" ;;
    init|openrc-init|openrc) 
      if has_cmd rc-service || has_cmd rc-update || [[ -d /run/openrc ]]; then INIT_SYSTEM="openrc"; else INIT_SYSTEM="sysvinit"; fi
      ;;
    runit) INIT_SYSTEM="runit" ;;
    s6-svscan) INIT_SYSTEM="s6" ;;
    dinit) INIT_SYSTEM="dinit" ;;
    *) 
      if [[ -d /run/systemd/system ]]; then INIT_SYSTEM="systemd";
      elif [[ -d /run/openrc ]]; then INIT_SYSTEM="openrc";
      elif has_cmd runit-init; then INIT_SYSTEM="runit";
      fi
      ;;
  esac
  log "Detected init: $INIT_SYSTEM (pid1=$pid1)"
}

build_comitia() {
  log "Building Comitia..."
  has_cmd meson || die "meson not found"
  has_cmd ninja || die "ninja not found"
  [[ -d build ]] || meson setup build --prefix="$PREFIX"
  meson configure build --prefix="$PREFIX" >/dev/null
  ninja -C build
}

install_comitia() {
  [[ $DO_INSTALL -eq 1 ]] || { log "Build-only done: ./build/comitia"; return; }
  log "Installing to $PREFIX..."
  $SUDO ninja -C build install

  # session desktop handling
  local session_dir="$PREFIX/share/wayland-sessions"
  local desktop="$session_dir/comitia.desktop"
  local bin="$PREFIX/bin/comitia"
  local exec_cmd="$bin"
  if [[ "$INIT_SYSTEM" != "systemd" ]] && has_cmd dbus-run-session; then
    exec_cmd="dbus-run-session -- $bin"
    log "Non-systemd init: wrapping session with dbus-run-session"
  fi
  $SUDO mkdir -p "$session_dir"
  log "Writing session desktop entry ($INIT_SYSTEM)"
  $SUDO tee "$desktop" >/dev/null <<EOF
[Desktop Entry]
Name=Comitia
Comment=Comitia Wayland compositor
Exec=$exec_cmd
TryExec=$bin
Type=Application
DesktopNames=comitia;wlroots
EOF

  log "Install complete. Config: $PREFIX/etc/comitia/config.toml or ~/.config/comitia/config.toml"
}

main() {
  cd "$(dirname "$0")"
  detect_os
  detect_init
  install_deps
  build_comitia
  install_comitia
}
main "$@"
