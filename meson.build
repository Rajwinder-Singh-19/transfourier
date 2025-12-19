project(
    'transfourier',
    'cpp',
    version: '0.1.2',
    default_options: ['buildtype=debug', 'cpp_std=gnu++20', 'cpp_args= -Wall -Werror'],
)

src = files('client.cpp', 'src/sigen.cpp')
inc = include_directories('include')

executable('client', src, include_directories: inc)