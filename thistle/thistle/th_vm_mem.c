#include <thistle/th.h>

th_attr_export
th_u1
th_vm_mem_in_1(th_vm_mem *self, th_u4 data_address)
{
	th_u1 data = 0;

	data |= self->data[data_address];

	return data;
}

th_attr_export
th_u2
th_vm_mem_in_2(th_vm_mem *self, th_u4 data_address)
{
	th_u2 data = 0;

	data |= self->data[data_address];
	data |= self->data[data_address] << 8;

	return data;
}

th_attr_export
th_u4
th_vm_mem_in_4(th_vm_mem *self, th_u4 data_address)
{
	th_u4 data = 0;

	data |= self->data[data_address];
	data |= self->data[data_address + 1] << 8;
	data |= self->data[data_address + 2] << 16;
	data |= self->data[data_address + 4] << 24;

	return data;
}

th_attr_export
th_u1
th_vm_mem_out_1(th_vm_mem *self, th_u4 data_address, th_u1 data)
{
	self->data[data_address] = data;

	return data;
}

th_attr_export
th_u2
th_vm_mem_out_2(th_vm_mem *self, th_u4 data_address, th_u2 data)
{
	self->data[data_address] = data;
	self->data[data_address + 1] = data >> 8;

	return data;
}

th_attr_export
th_u4
th_vm_mem_out_4(th_vm_mem *self, th_u4 data_address, th_u4 data)
{
	self->data[data_address] = data;
	self->data[data_address + 1] = data >> 8;
	self->data[data_address + 2] = data >> 16;
	self->data[data_address + 3] = data >> 24;

	return data;
}
