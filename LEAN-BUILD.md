# Historical development notes

For the current package use the [session guide](session/README.md). In these earlier examples set the shell variable repo to the absolute path of this checkout.

# XFCE Lean Build (N3710 target) — patch series notes

Branches: `lean-n3710` in each repo (`xfwm4`, `xfce4-panel`, `xfdesktop`).
Target: X11-only, Pentium N3710 / weak iGPU, lower RAM+CPU wakeups, keep core Windows-like UX and runtime config.

## What changed

### xfwm4 (`xfwm4`, branch `lean-n3710`)
- **Removed embedded compositor** (`src/compositor.c` deleted, ~5.4k LOC) and replaced with a tiny stub header for call-site compatibility.
- Dropped compositor/xpresent/epoxy build wiring and disabled those meson options by default.
- Removed compositor CLI flags (`--compositor`, `--vblank`) and compositor init paths.
- Removed compositor-only zoom/opacity wheel-frame behavior in event handling.
- Kept: floating/move/resize/snap, decorations, focus/stacking, workspaces, Alt-Tab/cycle, keyboard shortcuts, session, xfconf settings.

Runtime config: existing xfconf keys remain readable; compositor-related keys become no-ops.

### xfce4-panel (`xfce4-panel`, branch `lean-n3710`)
- Default build profile: **X11-only**, no Wayland/gtk-layer-shell, no introspection/vala docs.
- **Force in-process plugin loading** for external-marked plugins; no external wrapper fallback is started. This cuts per-plugin wrapper process/DBus overhead for the lean panel.
- Keep runtime panel config (xfconf) and core plugin UX.

Recommended minimal plugin set for this profile: `tasklist systray applicationsmenu launcher clock showdesktop separator actions`.

### xfdesktop (`xfdesktop`, branch `lean-n3710`)
- Lean profile: **X11-only, backdrop-only desktop**.
- Disabled by default/profile: file icons, desktop icon manager, thumbnailer, clipboard manager, icon-position migration, thunarx integration, mount notifications, video backdrop (gstreamer), Wayland.
- Kept: backdrop rendering, right-click menu, window list actions, xfconf-backed settings.

## Build (lean X11)

Prereqs: normal XFCE build deps for X11 GTK3 libs (glib/gtk/libxfce4ui/libxfce4util/xfconf/etc.). On a dev box, install distro `-dev` packages for those deps.

```sh
# xfwm4
cd "$repo"/xfwm4
meson setup build --prefix=/usr \
  -Dx11=enabled -Dcompositor=disabled -Dxpresent=disabled -Depoxy=disabled \
  -Dxsync=disabled -Dstartup-notification=disabled -Dxres=disabled -Dposwin=false -Dxi2=disabled
ninja -C build

# xfce4-panel
cd "$repo"/xfce4-panel
meson setup build --prefix=/usr \
  -Dx11=enabled -Dwayland=disabled -Dgtk-layer-shell=disabled \
  -Dintrospection=false -Dvala=disabled -Dgtk-doc=false -Ddbusmenu=auto
ninja -C build

# xfdesktop (backdrop-only)
cd "$repo"/xfdesktop
meson setup build --prefix=/usr \
  -Dx11=enabled -Dwayland=disabled -Ddesktop-icons=false -Dfile-icons=false \
  -Dthunarx=disabled -Dnotifications=disabled -Dvideo-backdrop=false -Dtests=false
ninja -C build
```

## Validation checklist (manual, on target)
- xfwm4: window open/close/move/resize/maximize/snap, Alt-Tab, workspace switch, decorations, keyboard shortcuts, settings persist via xfconf.
- panel: launches, tasklist shows windows, systray icons appear, applications menu opens, launcher works, clock updates, actions logout/reboot works.
- xfdesktop: wallpaper renders, right-click desktop menu works, no icon-manager load, settings persist.
- Measure: `ps -o pid,rss,comm -C xfwm4 -C xfce4-panel -C xfdesktop`, `smem`/`pmap -x`, binary sizes, idle wakeups.

## Known tradeoffs / next passes
- Compositor is gone (no vsync/shadows/transparency/zoom) — intended for N3710.
- Panel uses in-process core plugins; external plugin wrapper support is not part of the lean build. A `PanelPluginExternal` type-check stub remains for internal call sites.
- Systray is SNI/dbusmenu-only; legacy XEmbed-only tray apps will not show icons. Basic tray clients must provide StatusNotifierItem.
- The GTK launcher editor supports adding, reordering and removing application entries on libxfce4ui 4.20.x.
- Panel preferences use a GTK 3 item list on 4.20.x and the native item list on supported newer versions. See README.md for validation. Historical notes below describe the earlier build.
- xfdesktop thumbnailer support is replaced by a no-op stub in backdrop-only builds; wallpaper previews fall back to direct image loading.
- Xfdesktop session-client integration is compiled only when `libxfce4session-client` is available. Panel logout/reboot retains the `xfce4-session-logout` fallback when session-client support is absent.
- Xvfb smoke testing and isolated panel shutdown testing were performed; a complete X11 XFCE session-manager checklist and target-hardware validation are still required. The original compile/build verification did not include runtime testing.

## Build verification (lean-n3710, 2026-12-10)
All three repositories were rebuilt from fresh shallow clones of their committed `lean-n3710` branches.

### xfwm4
```sh
meson setup build --prefix=/usr \
  -Dx11=enabled -Dcompositor=disabled -Dxpresent=disabled -Depoxy=disabled \
  -Dxsync=disabled -Dstartup-notification=disabled -Dxres=disabled -Dposwin=false -Dxi2=disabled
ninja -C build
```
Result: **PASS**. One warning in untouched `src/moveresize.c`: `display_info` is set but not used.

### xfce4-panel
```sh
meson setup build --prefix=/usr \
  -Dx11=enabled -Dwayland=disabled -Dgtk-layer-shell=disabled \
  -Dintrospection=false -Dvala=disabled -Dgtk-doc=false -Ddbusmenu=auto
ninja -C build
```
Result: **PASS**, no compiler warnings. `libxfce4session-client` was not found and was skipped; `libxfce4ui` 4.20.2, `libxfce4windowing` 4.20.7, `libwnck` 43.2, and dbusmenu were found. The panel also builds against locally built libxfce4ui 4.21.10-dev with native APIs. Full rebuilds in existing `build/` directories with `ninja -C build -t clean && ninja -C build` also passed.

### xfdesktop
```sh
meson setup build --prefix=/usr \
  -Dx11=enabled -Dwayland=disabled -Ddesktop-icons=false -Dfile-icons=false \
  -Dthunarx=disabled -Dnotifications=disabled -Dvideo-backdrop=false -Dtests=false
ninja -C build
```
Result: **PASS**, no compiler warnings. `libxfce4session-client` was not found and was skipped; `libxfce4ui` 4.20.2 and `libxfce4windowing` 4.20.7 were found. Full rebuild in an existing `build/` directory with `ninja -C build -t clean && ninja -C build` also passed.

### Atomic follow-up commits added on lean-n3710
- **xfwm4:** none in this pass; branch already had `4758a6c`, `2218f15`, `aba7776`, `279032c` and builds.
- **xfce4-panel:** `914fe25`, `32bda45`, `038006a`, `18e21f9`, `894bf30`, `e1850e9`.
- **xfdesktop:** `f6e7af4`, `9220120`, `4276e2c`.

## Local verification after warning / shutdown fixes (2026-12-10)
Local source patches added on top of `lean-n3710`; not part of the earlier fresh-clone verification above.

### Source fixes
- **xfwm4 `src/moveresize.c`:** declare/initialize `display_info` only when `HAVE_XSYNC`; removes `-Wunused-but-set-variable` in lean builds while preserving XSync builds. Both `xsync=disabled` and `xsync=enabled` checks passed.
- **xfce4-panel `panel/panel-preferences-dialog.c`:** explicit `(void)i`; native `XfceItemList*` index use remains available, legacy shims discard it; removes `-Wunused-but-set-variable`.
- **xfce4-panel `panel/main.c`:** guard `g_object_unref (sm_client)` with `sm_client != NULL`. Without `libxfce4session-client`, `sm_client` remains `NULL`; shutdown previously produced `GLib-GObject-CRITICAL: g_object_unref: assertion 'G_IS_OBJECT (object)' failed`. A GDB backtrace identified `panel/main.c` shutdown. Reproduction after fix under `G_DEBUG=fatal-criticals` shuts down cleanly; normal `xfce4-panel --quit` smoke test also has no `CRITICAL` / `g_object_unref`.
- **xfce4-panel `panel/panel-module.c`:** correct misleading in-process comment; no-op `PANEL_MODULE_RUN_MODE_EXTERNAL` scaffolding removed. Actual lean path remains in-process only; no external wrapper fallback.

### Fresh rebuild (final patches)
Fresh out-of-tree Meson builds of all three repositories, X11-only lean flags from **Build (lean X11)** above:

```sh
ninja -C <build-dir>
```

Result: **PASS** for `xfwm4`, `xfce4-panel`, `xfdesktop`; **no compiler warnings/errors**. `meson test` reports **no tests defined** in this configuration. Build dirs are outside source repositories.

### Runtime checks performed
- Earlier isolated Xvfb smoke test: `xfwm4`, `xfce4-panel`, `xfdesktop` remained running.
- Panel shutdown reproduction: original `g_object_unref(NULL)` critical backtrace at `panel/main.c`; post-fix `G_DEBUG=fatal-criticals` test passes; final artifacts pass `xfce4-panel --quit`.
- Full checklist attempted separately; **not all items could be automated in the temporary harness**. Still required on target session: tasklist/systray icons, actual launcher item launch/edit expectations, actions logout/reboot, panel rendering details, clock timing, persistence after restart, session-manager integration, wallpaper pixel checks, complete window-manager checklist.
- Memory measurements were taken (`RSS`, `PSS`, `USS`, `Swap` from `smaps_rollup`) against currently loaded original XFCE vs isolated lean session. **No clean standalone A/B conclusion**; currently loaded original profile and temporary lean profile differ. No claim of across-the-board lower RAM; no target N3710/performance test.

### Known disabled checks in this environment
- `libxfce4session-client` not found.
- No session-manager test was run; no logout/reboot was invoked in nested testing.
- No N3710-specific validation; this does not imply N3710 is the only supported target.

## Separate `xfce2` LightDM session on this VM
Installed alongside regular XFCE without replacing it.

- Prefix: `/opt/xfce2`
  - lean `xfwm4`, `xfce4-panel`, `xfdesktop` installed;
  - session launcher `/opt/xfce2/bin/xfce2-session`;
  - `PATH` starts with `/opt/xfce2/bin`;
  - `LD_LIBRARY_PATH` starts with `/opt/xfce2/lib`;
  - `XDG_DATA_DIRS` starts with `/opt/xfce2/share`;
  - original `/usr/bin/*`, original XFCE session, and original `~/.config/xfce4` are not replaced.
- LightDM session file: `/usr/share/xsessions/xfce2.desktop`
  - `Name=xfce2`
  - `Exec=/opt/xfce2/bin/xfce2-session`
  - `Type=Application`
  - `DesktopNames=XFCE`
- Session type: X11.
- Original `/usr/bin/xfce4-session` starts the session; `PATH` selects lean `xfwm4`, `xfce4-panel`, `xfdesktop`.
- Separate profile roots:
  - `~/.config/xfce2`
  - `~/.cache/xfce2`
  - `~/.local/share/xfce2`
  - `~/.local/state/xfce2`
- Overrides available: `XFCE2_CONFIG_HOME`, `XFCE2_CACHE_HOME`, `XFCE2_DATA_HOME`, `XFCE2_STATE_HOME`.
- Regular `xfce` remains available. At next LightDM login choose **`xfce2`** instead of **Xfce Session**. If LightDM has already cached session types, restart LightDM or reboot from console; **not restarted during this session**.

Verification: fresh `/opt/xfce2` Meson install; session script passes `sh -n`; LightDM session file installed; Xvfb session test launched session-manager session and confirmed lean `/opt/xfce2/bin/xfwm4`, `/opt/xfce2/bin/xfce4-panel`, and `/opt/xfce2/bin/xfdesktop`. A real LightDM relogin was not performed.

### `xfce2` panel preferences + icons follow-up
- **Panel preferences root cause on system libxfce4ui 4.20.2:** `XFCE_TYPE_ITEM_LIST_VIEW` is absent; lean `#ifndef XFCE_TYPE_ITEM_LIST_VIEW` shims include no-op `xfce_item_list_store_insert_with_values`, `xfce_item_list_store_clear`, `xfce_item_list_view_set_model`, `xfce_item_list_model_set_index`, `xfce_item_list_view_get_selected_items`, etc. Panel launching/shutdown works, but panel-preferences list/controls need libxfce4ui >= 4.21.8.
- **Applied to `xfce2`, not original XFCE:** built `libxfce4ui` **4.21.8** into private `/opt/xfce2`; rebuilt `xfce4-panel` against it; no compiler warnings. Object inspection confirms undefined `xfce_item_list_*` references in `panel-preferences-dialog.c.o`, resolved by exports in private `/opt/xfce2/lib/libxfce4ui-2.so.0`. `ldd` for `/opt/xfce2/bin/xfce4-panel` picks `/opt/xfce2/lib`. Panel Preferences / Add New Items windows pass smoke test with `G_DEBUG=fatal-criticals`.
- `xfce2` restart for updated panel: `xfce4-panel --restart`, or relogin into `xfce2`.
- **Icons:** `gtk-update-icon-cache -f -t /usr/share/icons/elementary`, `gtk-update-icon-cache -f -t /usr/share/icons/hicolor`; `xfsettingsd`, `xfce4-panel`, `xfdesktop` reload/restart. Checks: `Gtk.IconTheme` finds `image-missing`, `elementary`, `hicolor`, relevant panel/application icons; installed panel plugin `Icon=` names resolve; scan found only hidden apps with unresolved icons; `xfw_window_get_icon()` returns non-NULL/nonblank pixbufs; `xfw_window_icon_is_fallback()` is false for checked visible windows. **No pixel/screenshot visual verification; cannot conclude icons are visually fixed.** If still broken, identify panel-plugin vs app/window icon, application, `image-missing` vs wrong/transparent/old icon, `xfce2` vs original `xfce`, `/Net/IconThemeName`, app `.desktop` `Icon=`, `WM_CLASS`.


