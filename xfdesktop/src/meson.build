xfdesktop_generated_sources = []

dbus_codegen = {
  'xfdesktop-file-manager-fdo': 'org.freedesktop.',
  'xfdesktop-file-manager': 'org.xfce.',
  'xfdesktop-thunar': 'org.xfce.',
  'xfdesktop-trash': 'org.xfce.',
}

foreach prefix, interface : dbus_codegen
  xfdesktop_generated_sources += gnome.gdbus_codegen(
    '@0@-proxy'.format(prefix),
    sources: '@0@-dbus.xml'.format(prefix),
    interface_prefix: interface,
    namespace: 'Xfdesktop',
    install_header: false,
  )
endforeach

xfdesktop_sources = [
  'main.c',
  'menu.c',
  'windowlist.c',
  'xfce-desktop.c',
  'xfdesktop-application.c',
  'xfdesktop-backdrop-cycler.c',
  'xfdesktop-backdrop-manager.c',
  'xfdesktop-backdrop-renderer.c',
  'xfdesktop-backdrop-media.c',
]

xfdesktop_sources += xfdesktop_generated_sources

if enable_x11
  xfdesktop_sources += 'xfdesktop-x11.c'
endif

# Lean N3710: desktop/file icons, clipboard, thumbnailer integration, and
# notifications are excluded from the build (backdrop-only desktop).

xfdesktop_sources += xfce_revision_h

executable(
  'xfdesktop',
  xfdesktop_sources,
  c_args: [
    '-DXFCEMODDIR="@0@/xfce4/modules"'.format(get_option('prefix') / get_option('libdir')),
    '-DG_LOG_DOMAIN="xfdesktop"',
  ],
  include_directories: [
    include_directories('..'),
    include_directories('../common'),
  ],
  dependencies: [
    gio_unix,
    gtk,
    libxfce4util,
    libxfce4ui,
    libxfce4windowing,
    libxfce4windowingui,
    libxfce4session_client,
    xfconf,
    desktop_menu_deps,
    desktop_icons_deps,
    x11_deps,
    wayland_deps,
    libm,
    video_backdrop_deps,
  ],
  link_with: [
    libxfdesktop,
  ],
  install: true,
  install_dir: get_option('prefix') / get_option('bindir'),
)

i18n.merge_file(
  input: 'xfdesktop.desktop.in',
  output: 'xfdesktop.desktop',
  type: 'desktop',
  po_dir: '../po',
  install: true,
  install_dir: get_option('prefix') / get_option('datadir') / 'xfce4' / 'applications',
)
