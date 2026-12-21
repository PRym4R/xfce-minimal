#!/bin/bash
set -euo pipefail
src=$(cd "$(dirname "$0")/.." && pwd)
out=$PWD
stage=$(mktemp -d)
echo "Build directory $stage"
cd "$stage"
prefix=/opt/xfce-minimal
export DESTDIR=$stage/root
dest=$DESTDIR$prefix
export PKG_CONFIG_PATH=$stage/pc LD_LIBRARY_PATH=$dest/lib
mkdir -p "$PKG_CONFIG_PATH"
for lib in libxfce4ui-4.20.2 libxfce4windowing-4.20.7; do
  if test -f "$out/$lib.tar.bz2"; then cp "$out/$lib.tar.bz2" .; else
    curl -fLO "https://archive.xfce.org/src/xfce/${lib%-*}/4.20/$lib.tar.bz2"
  fi
done
sha256sum -c <<EOF
5d3d67b1244a10cee0e89b045766c05fe1035f7938f0410ac6a3d8222b5df907  libxfce4ui-4.20.2.tar.bz2
01320b279648ab5b13263f8d260bc5958be599e1eaac77c4503598dfcf96c8bb  libxfce4windowing-4.20.7.tar.bz2
EOF
for file in *.tar.bz2; do tar xjf "$file"; done
refresh_pc() {
  for pc in "$dest"/lib/pkgconfig/*.pc; do
    sed "s|^prefix=.*|prefix=$dest|" "$pc" > "$PKG_CONFIG_PATH/${pc##*/}"
  done
}
(cd libxfce4ui-4.20.2 && ./configure --prefix="$prefix" --disable-introspection --disable-gtk-doc --disable-gladeui --disable-vala --disable-xfce4-about && make -j3 && make install)
refresh_pc
build() {
  name=$1; shift
  dir=$src/$name
  if [[ $name == libxfce* ]]; then dir=$stage/$name; fi
  meson setup "build-$name" "$dir" --prefix="$prefix" --libdir=lib --buildtype=plain -Db_ndebug=true -Dx11=enabled "$@"
  ninja -C "build-$name" -j3
  meson install -C "build-$name" --no-rebuild
  refresh_pc
}
build libxfce4windowing-4.20.7 -Dwayland=disabled -Dintrospection=false -Dvala=disabled -Dgtk-doc=false
build xfwm4 -Dcompositor=disabled -Dxpresent=disabled -Depoxy=disabled -Dxsync=disabled -Dstartup-notification=disabled -Dxres=disabled -Dposwin=false -Dxi2=disabled
build xfce4-panel -Dwayland=disabled -Dgtk-layer-shell=disabled -Dintrospection=false -Dvala=disabled -Dgtk-doc=false -Ddbusmenu=auto
build xfdesktop -Dwayland=disabled -Ddesktop-icons=false -Dfile-icons=false -Dthunarx=disabled -Dnotifications=disabled -Dvideo-backdrop=false -Dtests=false
bash "$src/session/package.sh" "$DESTDIR" "$out"
