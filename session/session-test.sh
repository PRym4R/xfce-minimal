#!/bin/bash
set -eu
cd "$HOME"
export XDG_RUNTIME_DIR=$(mktemp -d) XDG_CONFIG_HOME=$(mktemp -d) XDG_CACHE_HOME=$(mktemp -d)
export GSETTINGS_BACKEND=memory
xvfb-run -a -s "-screen 0 1366x768x24" bash -ec '
entry=/usr/share/xsessions/xfce-minimal.desktop
desktop-file-validate "$entry"
start=$(sed -n "s/^Exec=//p" "$entry")
test "$start" = /opt/xfce-minimal/start-session
begin=$EPOCHREALTIME
"$start" >minimal-session.log 2>&1 &
child=$!
seen_panel=0
seen_desktop=0
ready=0
SECONDS=0
while (( SECONDS < 60 )); do
  kill -0 "$child"
  if (( !seen_panel )) && pgrep -u "$UID" -x xfce4-panel >/dev/null; then
    seen_panel=1
    echo "panel $EPOCHREALTIME (start $begin)"
  fi
  if (( !seen_desktop )) && pgrep -u "$UID" -x xfdesktop >/dev/null; then
    seen_desktop=1
    echo "desktop $EPOCHREALTIME (start $begin)"
  fi
  if (( seen_desktop )) && xprop -root _XROOTPMAP_ID | grep -q "_XROOTPMAP_ID(PIXMAP)"; then
    ready=1
    echo "backdrop $EPOCHREALTIME (start $begin)"
    break
  fi
  sleep 0.2
done
test "$ready" = 1
sleep 3
for exe in xfwm4 xfce4-panel xfdesktop xfsettingsd mini-session; do
  pid=$(pgrep -u "$UID" -nx "$exe")
  path=$(readlink "/proc/$pid/exe")
  echo "$exe $path"
  if [[ $exe == xfce4-panel ]]; then grep ^Pss: /proc/$pid/smaps_rollup; fi
  case "$exe" in xfwm4|xfce4-panel|xfdesktop) test "$path" = "/opt/xfce-minimal/bin/$exe";; esac
done
export DBUS_SESSION_BUS_ADDRESS=$(tr "\0" "\n" < /proc/$pid/environ | sed -n "s/^DBUS_SESSION_BUS_ADDRESS=//p")
test -n "$DBUS_SESSION_BUS_ADDRESS"
xfconf-query -c xfce4-panel -p /panels/panel-1/plugin-ids
gdbus call --session --dest org.xfce.SessionManager --object-path /org/xfce/SessionManager --method org.xfce.Session.Manager.Logout false false
wait "$child"
echo "Session ended"'
