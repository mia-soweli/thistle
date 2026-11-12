#include <thistle/th.h>

th_attr_export
th_vm_mem *
th_vm_mem_walk(th_vm_mem *self, th_u4 data_address)
{
	for (; self != nil; self++)
	{
		if (data_address >= self->address && data_address < self->address_end)
			return self;
	}

	return nil;
}

th_attr_export
th_u1
th_vm_mem_in_1(th_vm_mem *self, th_u4 data_address)
{
	th_u1 data = 0;

	self = th_vm_mem_walk(self, data_address);
	data |= self->data[data_address];

	return data;
}

th_attr_export
th_u2
th_vm_mem_in_2(th_vm_mem *self, th_u4 data_address)
{
	th_u2 data = 0;

	self = th_vm_mem_walk(self, data_address);
	data |= self->data[data_address];
	data |= self->data[data_address] << 8;

	return data;
}

th_attr_export
th_u4
th_vm_mem_in_4(th_vm_mem *self, th_u4 data_address)
{
	th_u4 data = 0;

	self = th_vm_mem_walk(self, data_address);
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
	self = th_vm_mem_walk(self, data_address);
	self->data[data_address] = data;

	return data;
}

th_attr_export
th_u2
th_vm_mem_out_2(th_vm_mem *self, th_u4 data_address, th_u2 data)
{
	self = th_vm_mem_walk(self, data_address);
	self->data[data_address] = data;
	self->data[data_address + 1] = data >> 8;

	return data;
}

th_attr_export
th_u4
th_vm_mem_out_4(th_vm_mem *self, th_u4 data_address, th_u4 data)
{
	self = th_vm_mem_walk(self, data_address);
	self->data[data_address] = data;
	self->data[data_address + 1] = data >> 8;
	self->data[data_address + 2] = data >> 16;
	self->data[data_address + 3] = data >> 24;

	return data;
}

th_attr_export
th_u1
th_vm_mem_stack_in_1(th_vm_mem_stack *self)
{
	th_u1 data = 0;

	if (self->data_limit_p - 1 >= self->data)
	{
		data |= self->data_limit_p[-1]; self->data_limit_p -= 1;
	}

	return data;
}

th_attr_export
th_u2
th_vm_mem_stack_in_2(th_vm_mem_stack *self)
{
	th_u2 data = 0;

	if (self->data_limit_p - 2 >= self->data)
	{
		data |= self->data_limit_p[-2];
		data |= self->data_limit_p[-1] << 8; self->data_limit_p -= 2;
	}

	return data;
}

th_attr_export
th_u4
th_vm_mem_stack_in_4(th_vm_mem_stack *self)
{
	th_u4 data = 0;

	if (self->data_limit_p - 4 >= self->data)
	{
		data |= self->data_limit_p[-4];
		data |= self->data_limit_p[-3] << 8;
		data |= self->data_limit_p[-2] << 16;
		data |= self->data_limit_p[-1] << 24; self->data_limit_p -= 4;
	}

	return data;
}

th_attr_export
th_u1
th_vm_mem_stack_out_1(th_vm_mem_stack *self, th_u1 data)
{
	if (self->data_limit_p + 1 <= self->data_limit)
	{
		self->data_limit_p[0] = data; self->data_limit_p += 1;
	}

	return data;
}

th_attr_export
th_u2
th_vm_mem_stack_out_2(th_vm_mem_stack *self, th_u2 data)
{
	if (self->data_limit_p + 2 <= self->data_limit)
	{
		self->data_limit_p[0] = data;
		self->data_limit_p[1] = data >> 8; self->data_limit_p += 2;
	}

	return data;
}

th_attr_export
th_u4
th_vm_mem_stack_out_4(th_vm_mem_stack *self, th_u4 data)
{
	if (self->data_limit_p + 4 <= self->data_limit)
	{
		self->data_limit_p[0] = data;
		self->data_limit_p[1] = data >> 8;
		self->data_limit_p[2] = data >> 16;
		self->data_limit_p[3] = data >> 24; self->data_limit_p += 4;
	}

	return data;
}

th_attr_export
void
th_vm_interpret(th_vm *self, th_u2 inst)
{
	th_vm_op op = inst >> 12 & 0xf;
	th_vm_op_width op_width = inst >> 10 & 0x3;

	switch (op)
	{
		case th_vm_op_nil:
			break;

		case th_vm_op_load:
		case th_vm_op_load_relative:
			break;

		case th_vm_op_store:
		case th_vm_op_store_relative:
			break;

		case th_vm_op_bit_or:
			switch (op_width)
			{
				case th_vm_op_size_1:
					th_vm_mem_stack_out_1(&self->stack, th_vm_mem_stack_in_1(&self->stack) | th_vm_mem_stack_in_1(&self->stack));
					break;

				case th_vm_op_size_2:
					th_vm_mem_stack_out_2(&self->stack, th_vm_mem_stack_in_2(&self->stack) | th_vm_mem_stack_in_2(&self->stack));
					break;

				case th_vm_op_size_4:
					th_vm_mem_stack_out_4(&self->stack, th_vm_mem_stack_in_4(&self->stack) | th_vm_mem_stack_in_4(&self->stack));
					break;
			}

			break;

		case th_vm_op_bit_or_exclusive:
			switch (op_width)
			{
				case th_vm_op_size_1:
					th_vm_mem_stack_out_1(&self->stack, th_vm_mem_stack_in_1(&self->stack) ^ th_vm_mem_stack_in_1(&self->stack));
					break;

				case th_vm_op_size_2:
					th_vm_mem_stack_out_2(&self->stack, th_vm_mem_stack_in_2(&self->stack) ^ th_vm_mem_stack_in_2(&self->stack));
					break;

				case th_vm_op_size_4:
					th_vm_mem_stack_out_4(&self->stack, th_vm_mem_stack_in_4(&self->stack) ^ th_vm_mem_stack_in_4(&self->stack));
					break;
			}

			break;

		case th_vm_op_bit_and:
			switch (op_width)
			{
				case th_vm_op_size_1:
					th_vm_mem_stack_out_1(&self->stack, th_vm_mem_stack_in_1(&self->stack) & th_vm_mem_stack_in_1(&self->stack));
					break;

				case th_vm_op_size_2:
					th_vm_mem_stack_out_2(&self->stack, th_vm_mem_stack_in_2(&self->stack) & th_vm_mem_stack_in_2(&self->stack));
					break;

				case th_vm_op_size_4:
					th_vm_mem_stack_out_4(&self->stack, th_vm_mem_stack_in_4(&self->stack) & th_vm_mem_stack_in_4(&self->stack));
					break;
			}

			break;

		case th_vm_op_bit_not:
			switch (op_width)
			{
				case th_vm_op_size_1:
					th_vm_mem_stack_out_1(&self->stack, ~th_vm_mem_stack_in_1(&self->stack));
					break;

				case th_vm_op_size_2:
					th_vm_mem_stack_out_2(&self->stack, ~th_vm_mem_stack_in_2(&self->stack));
					break;

				case th_vm_op_size_4:
					th_vm_mem_stack_out_4(&self->stack, ~th_vm_mem_stack_in_4(&self->stack));
			}
	}
}
