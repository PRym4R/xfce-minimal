set -e
gcc -shared -fPIC prefs-test.c -o prefs-test.so $(pkg-config --cflags --libs gtk+-3.0)
export XDG_RUNTIME_DIR=$(mktemp -d) GSETTINGS_BACKEND=memory LC_ALL=C
export PATH="$HOME/local/bin:$PATH" LD_LIBRARY_PATH="$HOME/local/lib" XDG_DATA_DIRS="$HOME/local/share:/usr/share"
export XDG_CONFIG_HOME=$(mktemp -d)
cp -r ~/.config/xfce4 "$XDG_CONFIG_HOME/"
dbus-run-session -- xvfb-run -a bash -ec '
ids(){ xfconf-query -c xfce4-panel -p /panels/panel-1/plugin-ids | tail -n +3 | xargs; }
for phase in add remove restart; do
  module=$HOME/prefs-test.so
  if [ "$phase" = remove ]; then export REMOVE_PHASE=yes; fi
  if [ "$phase" = restart ]; then module=""; fi
  G_DEBUG=fatal-criticals GTK_MODULES=$module xfce4-panel --disable-wm-check >$phase.log 2>&1 &
  pid=$!
  sleep 3
  before=$(ids)
  echo "$phase before $before"
  if [ "$phase" = add ]; then
    read -r a b rest <<< "$before"
    expected="$b $a $rest"
  elif [ "$phase" = remove ]; then
    test "$before" = "$added"
  else
    test "$before" = "$expected"
  fi
  if [ "$phase" != restart ]; then
    xfce4-panel -p 1
    sleep 7
    grep -E "TEST|CRITICAL|ERROR|xfconf-WARNING" $phase.log
    kill -0 $pid
    after=$(ids)
    echo "$phase after $after"
    if [ "$phase" = add ]; then
      added=$after
      test "${added% *}" = "$expected"
    else
      test "$after" = "$expected"
    fi
  fi
  xfce4-panel -q
  wait $pid
done
echo "TEST persistence passed"'