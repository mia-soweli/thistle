#ifndef th_include_vm
#define th_include_vm
#define th_include_vm_impl

typedef struct th_vm th_vm;

struct th_vm
{
	th_vm_mem_stack stack;
	th_vm_mem_stack stack_return;
	th_vm_mem memory;
};

#endif
