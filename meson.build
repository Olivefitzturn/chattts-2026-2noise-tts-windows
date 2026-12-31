project('chattts_2026', 'c', version : '0.2.5', default_options : ['c_std=c11', 'warning_level=2'])

c = meson.get_compiler('c')
deps = [dependency('dl')]

executable('chattts_2026', 'bin/main.c', 'src/events.c', 'src/input.c', dependencies : deps, install : true)
