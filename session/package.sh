#!/bin/bash
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
root=${1:?staging root}
out=${2:?output directory}
prefix=$root/opt/xfce-minimal
test -x "$prefix/bin/xfdesktop"
install -Dm755 "$here/start-session" "$prefix/start-session"
desktop-file-validate "$here/xfce-minimal.desktop"
install -Dm644 "$here/xfce-minimal.desktop" "$root/usr/share/xsessions/xfce-minimal.desktop"
cc -Os -Wall -s "$here/mini-session.c" -o "$prefix/bin/mini-session" $(pkg-config --cflags --libs gtk+-3.0 gio-unix-2.0)
desktop-file-validate "$here/mini-logout.desktop"
install -Dm644 "$here/mini-logout.desktop" "$prefix/share/applications/mini-logout.desktop"
desktop-file-validate "$here/mini-trash.desktop"
install -Dm644 "$here/mini-trash.desktop" "$prefix/share/applications/mini-trash.desktop"
for component in xfwm4 xfce4-panel xfdesktop; do
  install -Dm644 "$here/../$component/COPYING" "$root/usr/share/doc/xfce-minimal/$component.COPYING"
done
for lib in libxfce4ui-4.20.2 libxfce4windowing-4.20.7; do
  install -Dm644 "$root/../$lib/COPYING" "$root/usr/share/doc/xfce-minimal/$lib.COPYING"
done
mkdir -p "$root/DEBIAN"
cat > "$root/DEBIAN/control" <<EOF
Package: xfce-minimal
Version: 0.1.0~alpha7
Architecture: $(dpkg --print-architecture)
Maintainer: Xfce Minimal local build <builder@localhost.invalid>
Section: x11
Priority: optional
Depends: libglib2.0-bin, xfce4-settings, xfconf, dbus-daemon, libgtk-3-0t64, libxfce4util7, libwnck-3-0, libgarcon-1-0, libgarcon-gtk3-1-0, libdbusmenu-gtk3-4, libdisplay-info2, librsvg2-common, adwaita-icon-theme, libxrandr2, libxinerama1, libxrender1, libxext6, libx11-6
Recommends: thunar, gvfs, xfce4-terminal, xfce4-screensaver
Description: Independent minimal Xfce derivative for X11
 Separate login session with an in-process panel and backdrop-only desktop.
EOF
dpkg-deb --root-owner-group -Zgzip -z3 --build "$root" "$out/xfce-minimal.deb"
