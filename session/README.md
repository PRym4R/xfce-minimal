# Xfce Minimal for Debian 13 (amd64)

This experimental X11 session uses mini-session and the distribution's xfsettingsd. The window manager, panel, backdrop manager and two supporting libraries are installed in /opt/xfce-minimal. A login entry is installed in /usr/share/xsessions. The package does not replace the stock Xfce session or select a default session.

## Trash in Alpha 7

Open Applications → System → Trash. Thunar can restore selected items or empty the trash. The launcher opens trash:/// on demand. It does not add an icon to the wallpaper. If you skip recommended packages, install thunar and gvfs to use this feature.

## Alpha 4 panel

New profiles use one panel with six items. Existing layouts are preserved. To try the defaults, log out of Xfce Minimal and run this as your own user from a text console with the same base XDG config directory.

    panel="${XDG_CONFIG_HOME:-$HOME/.config}/xfce-minimal/xfce4/xfconf/xfce-perchannel-xml/xfce4-panel.xml"
    mv -n -- "$panel" "$panel.before-alpha4"

The command skips an existing backup. Log back in. To restore the old layout, log out again, repeat the variable assignment and run

    mv -i -- "$panel.before-alpha4" "$panel"

## Alpha 3 limitations

mini-session starts the window manager, settings daemon, desktop and panel concurrently, plus xfce4-screensaver if installed. Verify locking before relying on it. There is no general XDG autostart, session restore, automatic crash recovery, or panel power management. Save work before logging out. Use the panel logout action or search for Log Out of Xfce Minimal in the applications menu. A window manager exit ends the session.

## Install and remove

On Debian 13 with an X11-capable display manager, open a terminal in the folder containing the package.

```sh
sudo apt install ./xfce-minimal.deb
```

Save your work, log out and choose **Xfce Minimal** in the session menu at login. To switch back, log out and choose your previous session. From that other session you can remove the package with the following command.

```sh
sudo apt remove xfce-minimal
```

Settings and caches remain under ~/.config/xfce-minimal and ~/.cache/xfce-minimal by default. These paths also apply to applications started in this session, so they may open with fresh preferences. Files in your home directory are shared. The session uses its own D-Bus session bus. Desktop portals, keyrings, screen locking, power management and display manager behavior have not been validated. Test in a disposable VM first.

## Build the package

From the repository root on Debian 13, install the prerequisites and run the build as a regular user. The package is written to the current directory.

```sh
sudo apt install build-essential meson ninja-build pkgconf gettext git bzip2 curl desktop-file-utils xfce4-dev-tools libgtk-3-dev libglib2.0-dev libxfce4util-dev libxfconf-0-dev libwnck-3-dev libgarcon-1-dev libgarcon-gtk3-1-dev libdbusmenu-gtk3-dev libx11-dev libxext-dev libxinerama-dev libxrandr-dev libxrender-dev libxi-dev libdisplay-info-dev librsvg2-common libstartup-notification0-dev libxres-dev libxtst-dev libxkbfile-dev libxklavier-dev libnotify-dev libepoxy-dev libxpresent-dev libgirepository1.0-dev
bash session/build.sh
```

The script checks both source archives against the hashes used for this build. If either is absent it fetches the matching upstream release. It builds under a new temporary directory and prints that path at startup. The directory remains available for inspection. Use a clean builder without Debian's older libxfce4windowing development headers, which can take precedence over the staged headers.

## Session test

Use a dedicated test account with no other graphical session. Install xvfb, xauth and x11-utils and run `bash session/session-test.sh` after installing the package. This reads the installed desktop entry, opens a virtual X display and logs out of the test session. The startup check does not test a graphical greeter.

## Alpha 2 startup

The panel and desktop share priority 25 so the session manager can launch both after xfsettingsd. In one Debian 13 QEMU/Xvfb run per version, the interval between detecting the panel and desktop processes fell from about 8 seconds to under 0.2 seconds. The test polls every 0.2 seconds. The backdrop timestamp records publication of the X11 root property, which can include a fallback background. It does not verify the image on a physical screen. Logout passed after the startup wait.

## Alpha 1 test results

In a Debian 13 amd64 QEMU guest with development dependencies present, the package installed, registered a separate session, started the three private binaries with xfsettingsd and xfce4-session, and returned ten IDs for the first panel. Logout requested four seconds after xfdesktop appeared timed out. With a 15-second wait, separate tests of D-Bus logout and xfce4-session-logout --logout --fast both completed. The virtual display lacked DPMS and an accessibility bus. A shutdown warning reported a failed Num Lock state write. Uninstallation removed the private directory and the session entry. Verification of the three stock packages reported no changed files. Reinstallation passed. A clean minimal system and physical login screen have not been tested.
