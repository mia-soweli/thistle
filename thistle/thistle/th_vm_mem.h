#ifndef th_include_vm_mem
#define th_include_vm_mem
#define th_include_vm_mem_impl

struct th_vm_mem
{
	th_u1 *data;
	th_u4 address;
	th_u4 address_end;
};

typedef struct th_vm_mem th_vm_mem;

extern th_attr_export th_u1 th_vm_mem_in_1(th_vm_mem *self, th_u4 data_address);
extern th_attr_export th_u2 th_vm_mem_in_2(th_vm_mem *self, th_u4 data_address);
extern th_attr_export th_u4 th_vm_mem_in_4(th_vm_mem *self, th_u4 data_address);

extern th_attr_export th_u1 th_vm_mem_out_1(th_vm_mem *self, th_u4 data_address, th_u1 data);
extern th_attr_export th_u2 th_vm_mem_out_2(th_vm_mem *self, th_u4 data_address, th_u2 data);
extern th_attr_export th_u4 th_vm_mem_out_4(th_vm_mem *self, th_u4 data_address, th_u4 data);

#endif
