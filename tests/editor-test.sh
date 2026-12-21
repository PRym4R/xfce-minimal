set -e
gcc -shared -fPIC editor-test.c -o editor-test.so $(pkg-config --cflags --libs gtk+-3.0)
export XDG_RUNTIME_DIR=$(mktemp -d) GSETTINGS_BACKEND=memory; export PATH="$HOME/local/bin:$PATH" LD_LIBRARY_PATH="$HOME/local/lib" XDG_DATA_DIRS="$HOME/local/share:/usr/share"
export XDG_CONFIG_HOME=$(mktemp -d)
cp -r ~/.config/xfce4 "$XDG_CONFIG_HOME/"
dbus-run-session -- xvfb-run -a bash -c '
for mode in edit verify; do
 if [ "$mode" = verify ]; then export VERIFY=yes; fi
 PANEL_DEBUG=module G_DEBUG=fatal-criticals GTK_MODULES=$HOME/editor-test.so xfce4-panel --disable-wm-check >$mode.log 2>&1 &
 pid=$!
 sleep 8
 grep -Ei "TEST|ABORT|ERROR|critical" $mode.log
 kill -0 $pid || exit 1
 xfce4-panel -q
 wait $pid
done'
