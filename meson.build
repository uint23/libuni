project(
  'libuni',
  'c',
  default_options: ['c_std=c89', 'warning_level=3', 'default_library=both']
)

inc = include_directories('include')
backend_inc = include_directories('vendor/utf8proc')

backend = static_library(
  'uni_backend',
  'source/backend_utf8proc.c',
  'vendor/utf8proc/utf8proc.c',
  include_directories: [inc, backend_inc],
  c_args: ['-DUTF8PROC_STATIC'],
  override_options: ['c_std=c99'],
  pic: true,
)

uni = library(
  'uni',
  'source/uni.c',
  include_directories: inc,
  objects: backend.extract_all_objects(recursive: false),
  install: true,
)

install_headers('include/uni.h')

pkg = import('pkgconfig')
pkg.generate(uni, name: 'libuni', description: 'Easy Unicode String Library in C')

subdir('tests')

