# Xfce Minimal

Xfce Minimal is an independently maintained derivative of [Xfce](https://www.xfce.org/) for computers with limited memory and processing power. It is not an official Xfce release and is neither affiliated with nor endorsed by the Xfce project.

This experimental X11 desktop builds on modified versions of the Xfce window manager (xfwm4), panel (xfce4-panel), and desktop manager (xfdesktop). The current alpha targets Debian 13 on amd64.

## Build and try it

Start with the [Debian build and installation guide](session/README.md). After installing the prerequisites, run the following from the repository root.

```sh
bash session/build.sh
sudo apt install ./xfce-minimal.deb
```

Log out and select **Xfce Minimal** at the X11 login screen. The package installs under `/opt/xfce-minimal` and keeps separate settings. Try it in a VM first. The session has been tested with Xvfb. A physical login screen, screen locking and power management still need testing.

## Source and attribution

| Directory | Role | License files |
| --- | --- | --- |
| [xfwm4](xfwm4/) | Window manager without the built-in compositor | [COPYING](xfwm4/COPYING) |
| [xfce4-panel](xfce4-panel/) | Panel and in-process plugins | [COPYING](xfce4-panel/COPYING), [COPYING.LIB](xfce4-panel/COPYING.LIB) |
| [xfdesktop](xfdesktop/) | Wallpaper and desktop menus without file icons | [COPYING](xfdesktop/COPYING) |

The [session directory](session/) contains the Debian packaging scripts and login entry. The [tests directory](tests/) contains GTK integration tests. [Historical build notes](LEAN-BUILD.md) document the earlier lean builds.

Please report issues with this derivative to its maintainers. Credit for the original components belongs to the [Xfce contributors](https://xfce.org/about/credits). Each component retains its own license and copyright notices.

## Panel compatibility

This build loads plugins in the panel process. Legacy force-all-external settings are ignored and left intact for other sessions. Plugins that require a pre-init hook are skipped because they need a separate wrapper process. A plugin crash can affect the whole panel.

In a Debian 13 Xvfb test with fatal GLib criticals enabled, both values of force-all-external loaded the applications menu, clock, task list and system tray. This checks loading only. The missing-icon fallback and pre-init rejection paths still need dedicated runtime tests.

## Launcher editor

Open a launcher’s properties, choose a local application file ending in .desktop, and drag rows into the desired order. Remove takes the selected entry out of the list. Save applies the list. Cancel discards changes. This editor does not change the commands inside desktop files.

The GTK integration test in tests/ assumes a disposable Linux user with this build installed under ~/local, a panel profile containing an empty launcher as the first launcher, and the Debian vim.desktop and python3.13.desktop entries. Run bash editor-test.sh from tests/ with GTK 3 development headers, Xvfb and D-Bus installed. The test copies the profile into a temporary configuration directory. Check edit.log and verify.log for the cancel, save and restart assertions.

## Panel preferences on stable distributions

On libxfce4ui 4.20.2, open Panel Preferences and select Items. The GTK list supports single selection, Add, Remove, Move Up, Move Down, Properties and About. Properties and About depend on plugin support. Builds with XfceItemListView use the native widget instead.

The Debian 13 integration test opened the real Items tab under Xvfb, moved items in both directions, added one item, restarted the panel, removed that item and restarted again. The saved order and membership matched after both restarts. Rapid edits triggered an Xfconf warning about a cancelled write. The final settings persisted in this test. Properties, About, the newer native widget and the optional session-client replacement handler still need runtime testing.

To repeat the GTK fallback test, run bash prefs-test.sh in tests/ from a disposable Linux account. It assumes a local installation under ~/local and a default panel 1 with at least three plugins. The script uses a temporary copy of the profile and requires GCC, pkg-config, GTK 3 headers, Xvfb, xauth, dbus-run-session and xfconf-query. It writes test logs and a GTK test module in the current directory.

See the [Debian package and session guide](session/README.md) for installation, removal and rebuild instructions.

