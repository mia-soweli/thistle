#ifndef th_include_vm
#define th_include_vm
#define th_include_vm_impl

typedef struct th_vm th_vm;
typedef struct th_vm_mem th_vm_mem;
typedef struct th_vm_mem_stack th_vm_mem_stack;

struct th_vm_mem
{
	th_u1 *data;
	th_u4 address;
	th_u4 address_end;
};

struct th_vm_mem_stack
{
	th_u1 *data;
	th_u1 *data_limit;
	th_u1 *data_limit_p;
};

struct th_vm
{
	th_vm_mem_stack stack;
	th_vm_mem_stack stack_return;
	th_vm_mem *mem;
};

extern th_attr_export th_vm_mem* th_vm_mem_walk(th_vm_mem *self, th_u4 data_address);

extern th_attr_export th_u1 th_vm_mem_in_1(th_vm_mem *self, th_u4 data_address);
extern th_attr_export th_u2 th_vm_mem_in_2(th_vm_mem *self, th_u4 data_address);
extern th_attr_export th_u4 th_vm_mem_in_4(th_vm_mem *self, th_u4 data_address);

extern th_attr_export th_u1 th_vm_mem_out_1(th_vm_mem *self, th_u4 data_address, th_u1 data);
extern th_attr_export th_u2 th_vm_mem_out_2(th_vm_mem *self, th_u4 data_address, th_u2 data);
extern th_attr_export th_u4 th_vm_mem_out_4(th_vm_mem *self, th_u4 data_address, th_u4 data);

extern th_attr_export th_u1 th_vm_mem_stack_in_1(th_vm_mem_stack *self);
extern th_attr_export th_u2 th_vm_mem_stack_in_2(th_vm_mem_stack *self);
extern th_attr_export th_u4 th_vm_mem_stack_in_4(th_vm_mem_stack *self);

extern th_attr_export th_u1 th_vm_mem_stack_out_1(th_vm_mem_stack *self, th_u1 data);
extern th_attr_export th_u2 th_vm_mem_stack_out_2(th_vm_mem_stack *self, th_u2 data);
extern th_attr_export th_u4 th_vm_mem_stack_out_4(th_vm_mem_stack *self, th_u4 data);

extern th_attr_export void th_vm_interpret(th_vm *self, th_u2 inst);

#endif
