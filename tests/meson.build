foreach name : ['at', 'casefold', 'charsize', 'cmp', 'iter', 'len', 'norm', 'rune', 'str', 'valid']
  exec = executable(name, name + '.c',
    include_directories: inc,
    link_with: uni,
    override_options: ['c_std=c99'],
  )
  test(name, exec)
endforeach

