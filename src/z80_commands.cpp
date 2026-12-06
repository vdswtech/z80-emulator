#include "z80_commands.h"

void FLAGS::set_sign() { sign = true; }
void FLAGS::set_zero() { zero= true; }
void FLAGS::set_halfcarry() { halfcarry= true; }
void FLAGS::set_parityoverflow() { parityoverflow= true; }
void FLAGS::set_addsubtract() { addsubtract= true; }
void FLAGS::set_carry() { carry= true; }

void z80_adc(byte* reg1, byte* reg2, FLAGS* flags)
{
	(*reg1) += (*reg2);
	if (flags->carry)
		(*reg1) += 1;
	if ((*reg1) == 0)
	{
		flags->set_zero();
	}
	if ((*reg1) & 0b000 && ! ((*reg2) & 0b000))
	{
		flags->set_halfcarry();
	}
	if ((*reg2) > 0xFF - (*reg1))
	{
		flags->set_carry();
		flags->set_parityoverflow();
	}
}

void z80_add(byte* reg1, byte* reg2, FLAGS* flags)
{
	(*reg1) += (*reg2);
	if ((*reg1) == 0)
	{
		flags->set_zero();
	}
	if ((*reg1) & 0b000 && ! ((*reg2) & 0b000))
	{
		flags->set_halfcarry();
	}
	if ((*reg2) > 0xFF - (*reg1))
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
	if ((*reg1) == 0)
	{
		flags->set_zero();
	}
	if ((*reg1) > 0xFF - (*reg2))
	{
		flags->set_carry();
		flags->set_parityoverflow();
	}
}

void z80_and(byte* reg, byte value, FLAGS* flags)
{
	(*reg) &= value;
	if ((*reg) == 0)
	{
		flags->set_zero();
	}
	if ((*reg) > 0xFF - value)
	{
		flags->set_carry();
		flags->set_parityoverflow();
	}
}

void z80_ccf(FLAGS* flags)
{
	if (flags->carry == true)
		flags->carry = false;
	else
		flags->carry = true;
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
	if ((*reg1) == 0)
	{
		flags->set_zero();
	}
}

void z80_or(byte* reg, byte value, FLAGS* flags)
{
	(*reg) |= value;
	if ((*reg) == 0)
	{
		flags->set_zero();
	}
}

void z80_sbc(byte* reg1, byte* reg2, FLAGS* flags)
{
	if ((*reg1) == 0)
	{
		flags->set_sign();
	}
	(*reg1) -= (*reg2);
	if (flags->carry)
		(*reg1) -= 1;
	if ((*reg1) == 0)
	{
		flags->set_zero();
	}
	if((*reg1) > 128)
	{
		flags->set_sign();
	}
	if((*reg1) > 128)
	{
		flags->set_sign();
		flags->set_carry();
	}
	if (((*reg1) | 0b000) == 0)
	{
		flags->set_halfcarry();
	}
}

void z80_rlca(byte* reg, FLAGS* flags)
{
	flags->carry = ((*reg) >> 6) & 1;
	(*reg) <<= 1;
	(*reg) |= flags->carry;
}

void z80_rla(byte* reg, FLAGS* flags)
{
	bool carry = flags->carry;
	flags->carry = ((*reg) >> 6) & 1;
	(*reg) <<= 1;
	(*reg) |= carry;
}

void z80_rrca(byte* reg, FLAGS* flags)
{
	flags->carry = (*reg) & 1;
	(*reg) >>= 1;
	(*reg) |= flags->carry;
}

void z80_rra(byte* reg, FLAGS* flags)
{
	bool carry = flags->carry;
	flags->carry = (*reg) & 1;
	(*reg) >>= 1;
	(*reg) |= carry;
}

void z80_sub(byte* reg1, byte* reg2, FLAGS* flags)
{
	if ((*reg1) == 0)
	{
		flags->set_sign();
	}
	(*reg1) -= (*reg2);
	if ((*reg1) == 0)
	{
		flags->set_zero();
	}
	if((*reg1) > 128)
	{
		flags->set_sign();
	}
	if((*reg1) > 128)
	{
		flags->set_sign();
		flags->set_carry();
	}
	if (((*reg1) | 0b000) == 0)
	{
		flags->set_halfcarry();
	}
}

void z80_sub(byte* reg, byte value, FLAGS* flags)
{
	if ((*reg) == 0)
	{
		flags->set_sign();
	}
	(*reg) -= value;
	if ((*reg) == 0)
	{
		flags->set_zero();
	}
	if((*reg) > 128)
	{
		flags->set_sign();
		flags->set_carry();
	}
	if (((*reg) | 0b000) == 0)
	{
		flags->set_halfcarry();
	}
}

void z80_xor(byte* reg1, byte* reg2, FLAGS* flags)
{
	(*reg1) ^= (*reg2);
	if ((*reg1) == 0)
	{
		flags->set_zero();
	}
}

void z80_xor(byte* reg, byte value, FLAGS* flags)
{
	(*reg) ^= value;
	if ((*reg) == 0)
	{
		flags->set_zero();
	}
}
