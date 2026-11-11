project('thistle', 'c', version: '0', meson_version: '>=1.1.0', default_options: ['c_std=c89','warning_level=3'])

th_compiler_c = meson.get_compiler('c')
th_compiler_c_args_link = []
th_compiler_c_args = []

th_compiler_c_args_link += th_compiler_c.get_supported_link_arguments()
th_compiler_c_args += th_compiler_c.get_supported_arguments(
	'-fvisibility=hidden',
	'-fvisibility-inlines-hidden',
	'-Werror=declaration-after-statement',
	'-Werror=format-security',
	'-Werror=format=2',
	'-Werror=implicit',
	'-Werror=implicit-fallthrough',
	'-Werror=implicit-function-declaration',
	'-Werror=incompatible-pointer-types',
	'-Werror=strict-aliasing',
	'-Wpedantic',
)

add_project_arguments(th_compiler_c_args, language: 'c')
add_project_link_arguments(th_compiler_c_args_link, language: 'c')

thl_system_source_include = []
thl_system_source = []

thl_system_source_include += [ 'thistle_system' ]
thl_system_source += [
	'thistle_system/thistle_system/th_system.c',
	'thistle_system/thistle_system/th_system.h',
	'thistle_system/thistle_system/th_system_io.c',
	'thistle_system/thistle_system/th_system_io.h',
]

thl_system_source_include += [ 'thistle_system/thistle_system_p' ]
thl_system_source += [
	'thistle_system/thistle_system_p/thistle_system/th_system_type.h',
	'thistle_system/thistle_system_p/thistle_system/th_system_type_attributes.h',
]

thl_source_include = []
thl_source = []

thl_source_include += [ 'thistle' ]
thl_source += [
	'thistle/thistle/th.c',
	'thistle/thistle/th.h',
	'thistle/thistle/th_vm.c',
	'thistle/thistle/th_vm.h',
	'thistle/thistle/th_vm_op.c',
	'thistle/thistle/th_vm_op.h',
]

thl_system = library('thistle_system', sources: thl_system_source, include_directories: thl_system_source_include)
thl_system_dep = declare_dependency(link_with: thl_system, include_directories: thl_system_source_include)
thl = library('thistle', sources: thl_source, include_directories: thl_source_include, dependencies: thl_system_dep)

summary({})
