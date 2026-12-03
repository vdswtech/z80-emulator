#include "z80_commands.h"

void FLAGS::set_sign() { sign = true; }
void FLAGS::set_zero() { zero= true; }
void FLAGS::set_halfcarry() { halfcarry= true; }
void FLAGS::set_parityoverflow() { parityoverflow= true; }
void FLAGS::set_addsubtract() { addsubtract= true; }
void FLAGS::set_carry() { carry= true; }

void z80_add(byte* modify, byte* adding, FLAGS* flags)
{
	(*modify) += (*adding);
	if ((*modify) == 0)
	{
		flags->set_zero();
	}
	if ((*modify) & 0b000 && ! ((*adding) & 0b000))
	{
		flags->set_halfcarry();
	}
	if ((*adding) > 0xFF - (*modify))
	{
		flags->set_carry();
		flags->set_parityoverflow();
	}
}

void z80_add(byte* reg, byte value, FLAGS* flags)
{
	(*reg) += value;
	if ((*reg) == 0)
	{
		flags->set_zero();
	}
	if ((*reg) & 0b000)
	{
		flags->set_halfcarry();
	}
	if ((*reg) > 0xFF - value)
	{
		flags->set_carry();
		flags->set_parityoverflow();
	}
}

void z80_and(byte* reg1, byte* reg2, FLAGS* flags)
{
	(*reg1) &= (*reg2);
}

void z80_and(byte* reg, byte value, FLAGS* flags)
{
	(*reg) &= value;
}

void z80_dec8(byte* reg, FLAGS* flags)
{
	if ((*reg) == 0)
	{
		flags->set_sign();
	}
	(*reg) -= 1;
	if ((*reg) == 0)
	{
		flags->set_zero();
	}
}

void z80_dec16(word* registers, FLAGS* flags)
{
	(*registers) -= 1;
}

void z80_halt(bool* running)
{
	(*running) = false;
}

void z80_inc8(byte* reg, FLAGS* flags)
{
	(*reg) += 1;
	if ((*reg) == 0)
	{
		flags->set_zero();
	}
}

void z80_inc16(word* registers, FLAGS* flags)
{
	(*registers) += 1;
}

void z80_ld(byte* to, byte* from)
{
	(*to) = (*from);
}

void z80_ld_value(byte* reg, byte value)
{
	(*reg) = value;
}

void z80_ld(word* register16, byte upper_memory, byte lower_memory)
{
	(*register16) = ((word)upper_memory << 8 | lower_memory);
}

void z80_nop()
{
	return;
}
void z80_or(byte* reg1, byte* reg2, FLAGS* flags)
{
	(*reg1) |= (*reg2);
}

void z80_or(byte* reg, byte value, FLAGS* flags)
{
	(*reg) |= value;
}

void z80_sub(byte* reg1, byte* reg2, FLAGS* flags)
{
	(*reg1) -= (*reg2);
}

void z80_sub(byte* reg, byte value, FLAGS* flags)
{
	(*reg) -= value;
}

void z80_xor(byte* reg1, byte* reg2, FLAGS* flags)
{
	(*reg1) ^= (*reg2);
}

void z80_xor(byte* reg, byte value, FLAGS* flags)
{
	(*reg) ^= value;
}
