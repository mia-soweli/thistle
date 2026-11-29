</$objtype/mkfile

CFLAGS=$CFLAGS -Ithistle_system -Ithistle_system/thistle_system_p9 -Ithistle

thl_system=libthistle_system.a
thl_system_o=\
	thistle_system/thistle_system/th_system.$O\

thl_system_h=\
	thistle_system/thistle_system/th_system.h\
	thistle_system/thistle_system/th_system_io.h\
	thistle_system/thistle_system_p9/thistle_system/th_system_type.h\
	thistle_system/thistle_system_p9/thistle_system/th_system_type_attributes.h\

thl=libthistle.a
thl_o=\
	thistle/thistle/th.$O\
	thistle/thistle/th_vm.$O\
	thistle/thistle/th_vm_mem.$O\
	thistle/thistle/th_vm_mem_stack.$O\

thl_h=\
	thistle/thistle/th.h\
	thistle/thistle/th_vm.h\
	thistle/thistle/th_vm_mem.h\
	thistle/thistle/th_vm_mem_stack.h\

all:V: $thl $thl_system

clean:V:
	rm -f */*/*.[$OS] */*.[$OS]

$thl(%.$O):N:	%.$O
$thl:	${thl_o:%=$thl(%)}
	ar vu $target $newmember

$thl_system(%.$O):N:	%.$O
$thl_system:	${thl_system_o:%=$thl_system(%)}
	ar vu $target $newmember

%.$O:	$thl_system_h $thl_h

%.$O:	%.c
	$CC $CFLAGS -o $target $stem.c
