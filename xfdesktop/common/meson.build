common_generated_sources = []

common_generated_sources += gnome.genmarshal(
  'xfdesktop-marshal',
  sources: 'xfdesktop-marshal.list',
  prefix: 'xfdesktop_marshal',
  internal: true,
  install_header: false,
)


libxfdesktop = static_library(
  'libxfdesktop',
  [
    'xfdesktop-common.c',
    'xfdesktop-extensions.c',
    'xfdesktop-keyboard-shortcuts.c',
    'xfdesktop-mime-type.c',
    'xfdesktop-thumbnailer-stub.c',
  ] + common_generated_sources,
  c_args: [
    '-DBACKGROUNDS_DIR="@0@/backgrounds/xfce"'.format(get_option('prefix') / get_option('datadir')),
  ],
  include_directories: [
    include_directories('../src'),
  ],
  dependencies: [
    gio_unix,
    gtk,
    libxfce4util,
    libxfce4windowing,
    libxfce4ui,
    xfconf,
  ],
  install: false,
)
