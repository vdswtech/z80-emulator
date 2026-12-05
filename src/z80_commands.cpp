#include "z80_commands.h"

void FLAGS::set_sign() { sign = true; }
void FLAGS::set_zero() { zero= true; }
void FLAGS::set_halfcarry() { halfcarry= true; }
void FLAGS::set_parityoverflow() { parityoverflow= true; }
void FLAGS::set_addsubtract() { addsubtract= true; }
void FLAGS::set_carry() { carry= true; }
void FLAGS::reset_sign() { sign = false; }
void FLAGS::reset_zero() { zero= false; }
void FLAGS::reset_halfcarry() { halfcarry= false; }
void FLAGS::reset_parityoverflow() { parityoverflow= false; }
void FLAGS::reset_addsubtract() { addsubtract= false; }
void FLAGS::reset_carry() { carry= false; }

void z80_add(byte* modify, byte* adding, FLAGS* flags)
{
	byte result = (*modify) + (*adding);

	// add/subtract
	flags->reset_addsubtract();

	// sign
	byte sign_result = result & 0x80;
	if (sign_result)
	{
		flags->set_sign();
	}
	else
	{
		flags->reset_sign();
	}

	// zero
	if (result == 0)
	{
		flags->set_zero();
	}
	else
	{
		flags->reset_zero();
	}

	// parity/overflow
	// technique borrowed from Z80 manual, p81
	// overflow only happens when both addends have same sign and result is different sign
	// so you can simply check that the result has different signs from both addends.
	byte sign_modify = (*modify) & 0x80;
	byte sign_adding = (*adding) & 0x80;
	if (sign_result != sign_modify && sign_result != sign_adding)
	{
		flags->set_parityoverflow();
	}
	else
	{
		flags->reset_parityoverflow();
	}

	// carry
	// note that having a carry from 7th bit is distinct from parity/overflow
	//   11000000 (-64)
	// + 01111111 (127) 
	//  101111111 (63) carry, no overflow
	// you should be able to detect carry from 7th bit if the result is smaller than the original number
	// as that means the bits rolled over
	if (result < (*modify))
	{
		flags->set_carry();
	}
	else
	{
		flags->reset_carry();
	}

	// half carry
	// do the same thing as carry, but bit mask for the first 4 bits
	if ((result & 0b1111) < ((*modify) & 0b1111))
	{
		flags->set_halfcarry();
	}
	else
	{
		flags->reset_halfcarry();
	}
	
	(*modify) = result;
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
