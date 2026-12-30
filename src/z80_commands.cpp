#include "z80_commands.h"
#include <format>
#include <stdexcept>

void FLAGS::set_sign()
{
	sign = true;
}

void FLAGS::set_zero()
{
	zero= true;
}

void FLAGS::set_halfcarry()
{
	halfcarry= true;
}

void FLAGS::set_parityoverflow()
{
	parityoverflow= true;
}

void FLAGS::set_addsubtract()
{
	addsubtract= true;
}

void FLAGS::set_carry()
{
	carry= true;
}

void z80_adc(byte* reg1, byte* reg2, FLAGS* flags)
{
	byte result = (*reg1) + (*reg2);
	byte sign_result = result & 0x80;
	byte sign_reg1 = (*reg1) & 0x80;
	byte sign_reg2 = (*reg2) & 0x80;
	if (sign_result)
		flags->set_sign();
	if (flags->carry)
		result += 1;
	if ((*reg1) == 0)
		flags->set_zero();
	if ((result & 0b1111) < ((*reg1) & 0b1111))
		flags->set_halfcarry();
	if (result < (*reg2))
		flags->set_carry();
	if (sign_result != sign_reg1 && sign_result != sign_reg2)
		flags->set_parityoverflow();
	(*reg1) = result;
}

void z80_add(byte* reg1, byte* reg2, FLAGS* flags)
{
	byte result = (*reg1) + (*reg2);
	byte sign_result = result & 0x80;
	byte sign_reg1 = (*reg1) & 0x80;
	byte sign_reg2 = (*reg2) & 0x80;
	if (sign_result)
		flags->set_sign();
	if (result == 0)
		flags->set_zero();
	if ((result & 0b1111) < ((*reg1) & 0b1111))
		flags->set_halfcarry();
	if (result < (*reg2))
		flags->set_carry();
	if (sign_result != sign_reg1 && sign_result != sign_reg2)
		flags->set_parityoverflow();
	(*reg1) = result;
}

void z80_add(byte* reg, byte value, FLAGS* flags)
{
	byte result = (*reg) + value;
	byte sign_result = result & 0x80;
	byte sign_reg = (*reg) & 0x80;
	byte sign_value = value & 0x80;
	if (sign_result)
		flags->set_sign();
	if (result == 0)
		flags->set_zero();
	if ((result & 0b1111) < ((*reg) & 0b1111))
		flags->set_halfcarry();
	if (result < value)
		flags->set_carry();
	if (sign_result != sign_reg && sign_result != sign_value)
		flags->set_parityoverflow();
	(*reg) = result;
}

void z80_add_word(word* reg1, word* reg2, FLAGS* flags)
{
	word result = (*reg1) + (*reg2);
	word sign_result = result & 0x80;
	word sign_reg1 = (*reg1) & 0x80;
	word sign_reg2 = (*reg2) & 0x80;
	if (sign_result)
		flags->set_sign();
	if (result == 0)
		flags->set_zero();
	if ((result & 0b1111) < ((*reg1) & 0b1111))
		flags->set_halfcarry();
	if (result < (*reg2))
		flags->set_carry();
	if (sign_result != sign_reg1 && sign_result != sign_reg2)
		flags->set_parityoverflow();
	(*reg1) = result;
}

void z80_add_word(word* reg, word value, FLAGS* flags)
{
	word result = (*reg) + value;
	word sign_result = result & 0x80;
	word sign_reg = (*reg) & 0x80;
	word sign_value = value & 0x80;
	if (sign_result)
		flags->set_sign();
	if (result == 0)
		flags->set_zero();
	if ((result & 0b1111) < ((*reg) & 0b1111))
		flags->set_halfcarry();
	if (result < value)
		flags->set_carry();
	if (sign_result != sign_reg && sign_result != sign_value)
		flags->set_parityoverflow();
	(*reg) = result;
}

void z80_and(byte* reg1, byte* reg2, FLAGS* flags)
{
	word result = (*reg1) &= (*reg2);
	word sign_result = result & 0x80;
	word sign_reg1 = (*reg1) & 0x80;
	word sign_reg2 = (*reg2) & 0x80;
	if (sign_result)
		flags->set_sign();
	if (result == 0)
		flags->set_zero();
	if ((result & 0b1111) < ((*reg1) & 0b1111))
		flags->set_halfcarry();
	if (result < (*reg2))
		flags->set_carry();
	if (sign_result != sign_reg1 && sign_result != sign_reg2)
		flags->set_parityoverflow();
	(*reg1) = result;
}

void z80_and(byte* reg, byte value, FLAGS* flags)
{
	word result = (*reg) &= value;
	word sign_result = result & 0x80;
	word sign_reg = (*reg) & 0x80;
	word sign_value = value & 0x80;
	if (sign_result)
		flags->set_sign();
	if (result == 0)
		flags->set_zero();
	if ((result & 0b1111) < ((*reg) & 0b1111))
		flags->set_halfcarry();
	if (result < value)
		flags->set_carry();
	if (sign_result != sign_reg && sign_result != sign_value)
		flags->set_parityoverflow();
	(*reg) = result;
}

void z80_call(word* pc, word* sp, word nn, Memory* memory)
{
	(*pc) = (*pc) + 3;
	memory->write16((*sp), (*pc));
	(*pc) = nn;
	(*sp) += 2;
}

void z80_call(word* pc, word* sp, condition_t cc, word nn, Memory* memory, FLAGS* flags)
{
	bool condition;
	switch (cc)
	{
        case condition_t::nz:
			condition = (!flags->zero);
			break;
        case condition_t::z:
			condition = (flags->zero);
			break;
        case condition_t::nc:
			condition = (!flags->carry);
			break;
        case condition_t::c:
			condition = (flags->carry);
			break;
        case condition_t::po:
			condition = (!flags->parityoverflow);
			break;
        case condition_t::pe:
			condition = (flags->parityoverflow);
			break;
        case condition_t::p:
			condition = (!flags->sign);
			break;
        case condition_t::m:
			condition = (flags->sign);
			break;
		default:
			throw std::invalid_argument(std::format("call does not support condition type {}", static_cast<byte>(cc)));
	}
	if (condition)
	{
		(*pc) = (*pc) + 3;
		memory->write16((*sp), (*pc));
		(*pc) = nn;
		(*sp) += 2;
	}
}

void z80_ccf(FLAGS* flags)
{
	flags->carry = ! flags->carry;
}

void z80_cpl(byte* reg1, FLAGS* flags)
{
	for (uint8_t i=0; i<8; i++)
		(*reg1) = ((*reg1) ^ (1 << i));
	flags->addsubtract = false;
}

void z80_dec8(byte* reg, FLAGS* flags)
{
	byte result = (*reg) -= 1;
	byte sign_result = result & 0x80;
	byte sign_reg = (*reg) & 0x80;
	byte sign_value = ((*reg) -= 1) & 0x80;
	if (sign_result)
		flags->set_sign();
	if (result == 0)
		flags->set_zero();
	if ((result & 0b1111) < ((*reg) & 0b1111))
		flags->set_halfcarry();
	if (result < (*reg))
		flags->set_carry();
	if (sign_result != sign_reg && sign_result != sign_value)
		flags->set_parityoverflow();
	(*reg) = result;
}

void z80_dec16(word* registers)
{
	(*registers) -= 1;
}

void z80_djnz(byte* reg, word* pc, int jmp)
{
	(*reg) -= 1;
	if ((*reg) != 0)
		(*pc) += (jmp + 2);
}

void z80_ex(word* reg, word* reg_p)
{
	word tmp = (*reg);
	(*reg) = (*reg_p);
	(*reg_p) = tmp;
}

void z80_exx(word* BC, word* BC_p, word* DE, word* DE_p, word* HL, word* HL_p)
{
	word tmp;

	/*
	 * Swap BC and BC_p
	 */

	tmp = (*BC);
	(*BC) = (*BC_p);
	(*BC_p) = tmp;

	/*
	 * Swap DE and DE_p
	 */

	tmp = (*DE);
	(*DE) = (*DE_p);
	(*DE_p) = tmp;

	/*
	 * Swap HL and HL_p
	 */

	tmp = (*HL);
	(*HL) = (*HL_p);
	(*HL_p) = tmp;
}

void z80_halt(bool* running)
{
	(*running) = false;
}

void z80_inc8(byte* reg, FLAGS* flags)
{
	byte result = (*reg) += 1;
	byte sign_result = result & 0x80;
	byte sign_reg = (*reg) & 0x80;
	byte sign_value = ((*reg) += 1) & 0x80;
	if (sign_result)
		flags->set_sign();
	if (result == 0)
		flags->set_zero();
	if ((result & 0b1111) < ((*reg) & 0b1111))
		flags->set_halfcarry();
	if (result < (*reg))
		flags->set_carry();
	if (sign_result != sign_reg && sign_result != sign_value)
		flags->set_parityoverflow();
	(*reg) = result;
}

void z80_inc16(word* registers)
{
	(*registers) += 1;
}

void z80_jp(word *pc, word nn)
{
	(*pc) = nn;
}

void z80_jp(word *pc, word *reg)
{
	(*pc) = (*reg);
}

void z80_jp(word *pc, condition_t cc, word nn, FLAGS* flags)
{
	bool condition;
	switch (cc)
	{
        case condition_t::nz:
			condition = (!flags->zero);
			break;
        case condition_t::z:
			condition = (flags->zero);
			break;
        case condition_t::nc:
			condition = (!flags->carry);
			break;
        case condition_t::c:
			condition = (flags->carry);
			break;
        case condition_t::po:
			condition = (!flags->parityoverflow);
			break;
        case condition_t::pe:
			condition = (flags->parityoverflow);
			break;
        case condition_t::p:
			condition = (!flags->sign);
			break;
        case condition_t::m:
			condition = (flags->sign);
			break;
		default:
			throw std::invalid_argument(std::format("jp does not support condition type {}", static_cast<byte>(cc)));
	}
	if (condition)
		(*pc) = nn;
}

void z80_jr(word* pc, int  jmp)
{
	(*pc) += (jmp + 2);
}

void z80_jr(word* pc, condition_t c, int jmp, FLAGS* flags)
{
	bool condition {};
	switch (c)
	{
        case condition_t::nz:
			condition = (!flags->zero);
			break;
        case condition_t::z:
			condition = (flags->zero);
			break;
        case condition_t::nc:
			condition = (!flags->carry);
			break;
        case condition_t::c:
			condition = (flags->carry);
			break;
		default:
			throw std::invalid_argument(std::format("jr does not support condition type {}", static_cast<byte>(c)));
	}
	if (condition)
		(*pc) += (jmp + 2);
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

void z80_ld_value(word* reg, word value)
{
	(*reg) = value;
}

void z80_ld(word* reg1, word* reg2)
{
	(*reg1) = (*reg2);
}

void z80_nop()
{
	return;
}

void z80_or(byte* reg1, byte* reg2, FLAGS* flags)
{
	byte result = (*reg1) | (*reg2);
	byte sign_result = result & 0x80;
	byte sign_reg1 = (*reg1) & 0x80;
	byte sign_reg2 = (*reg2) & 0x80;
	if (sign_result)
		flags->set_sign();
	if (result == 0)
		flags->set_zero();
	if ((result & 0b1111) < ((*reg1) & 0b1111))
		flags->set_halfcarry();
	if (result < (*reg2))
		flags->set_carry();
	if (sign_result != sign_reg1 && sign_result != sign_reg2)
		flags->set_parityoverflow();
	(*reg1) = result;
}

void z80_or(byte* reg, byte value, FLAGS* flags)
{
	byte result = (*reg) | value;
	byte sign_result = result & 0x80;
	byte sign_reg = (*reg) & 0x80;
	byte sign_value = value & 0x80;
	if (sign_result)
		flags->set_sign();
	if (result == 0)
		flags->set_zero();
	if ((result & 0b1111) < ((*reg) & 0b1111))
		flags->set_halfcarry();
	if (result < value)
		flags->set_carry();
	if (sign_result != sign_reg && sign_result != sign_value)
		flags->set_parityoverflow();
	(*reg) = result;
}

void z80_pop(word* sp, byte *reg1, byte* reg2, Memory* memory)
{
	memory->write8((*sp), (*reg1));
	(*sp) += 1;
	memory->write8((*sp), (*reg2));
	(*sp) += 1;
}

void z80_push(word* sp, byte *reg1, byte* reg2, Memory* memory)
{
	(*sp) -= 1;
	memory->write8((*sp), (*reg1));
	(*sp) -= 1;
	memory->write8((*sp), (*reg2));
}

void z80_ret(word* pc, word* sp, Memory* memory)
{
	(*pc) = memory->read16((*sp));
	(*sp) -= 2;
}

void z80_ret(word* pc, word* sp, condition_t cc, Memory *memory, FLAGS* flags)
{
	bool condition;
	switch (cc)
	{
        case condition_t::nz:
			condition = (!flags->zero);
			break;
        case condition_t::z:
			condition = (flags->zero);
			break;
        case condition_t::nc:
			condition = (!flags->carry);
			break;
        case condition_t::c:
			condition = (flags->carry);
			break;
        case condition_t::po:
			condition = (!flags->parityoverflow);
			break;
        case condition_t::pe:
			condition = (flags->parityoverflow);
			break;
        case condition_t::p:
			condition = (!flags->sign);
			break;
        case condition_t::m:
			condition = (flags->sign);
			break;
		default:
			throw std::invalid_argument(std::format("ret does not support condition type {}", static_cast<byte>(cc)));
	}
	if (condition)
	{
		(*pc) = memory->read16((*sp));
		(*sp) -= 2;
	}
}

void z80_sbc(byte* reg1, byte* reg2, FLAGS* flags)
{
	byte result = (*reg1) - (*reg2) - flags->carry;
	byte sign_result = result & 0x80;
	byte sign_reg1 = (*reg1) & 0x80;
	byte sign_reg2 = (*reg2) & 0x80;
	if (sign_result)
		flags->set_sign();
	if (result == 0)
		flags->set_zero();
	if ((result & 0b1111) < ((*reg1) & 0b1111))
		flags->set_halfcarry();
	if (result < (*reg2))
		flags->set_carry();
	if (sign_result != sign_reg1 && sign_result != sign_reg2)
		flags->set_parityoverflow();
	(*reg1) = result;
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

void z80_rst(word* pc, word* new_pc, word* sp, Memory* memory)
{
	(*pc) += 1;
	memory->write8((*sp), (*pc));
	(*pc) = (*new_pc);
}

void z80_scf(FLAGS *flags)
{
	flags->set_carry();
	flags->halfcarry = false;
	flags->addsubtract = false;
}

void z80_sub(byte* reg1, byte* reg2, FLAGS* flags)
{
	byte result = (*reg1) - (*reg2);
	byte sign_result = result & 0x80;
	byte sign_reg1 = (*reg1) & 0x80;
	byte sign_reg2 = (*reg2) & 0x80;
	if (sign_result)
		flags->set_sign();
	if (result == 0)
		flags->set_zero();
	if ((result & 0b1111) < ((*reg1) & 0b1111))
		flags->set_halfcarry();
	if (result < (*reg2))
		flags->set_carry();
	if (sign_result != sign_reg1 && sign_result != sign_reg2)
		flags->set_parityoverflow();
	(*reg1) = result;
}

void z80_sub(byte* reg, byte value, FLAGS* flags)
{
	byte result = (*reg) - value;
	byte sign_result = result & 0x80;
	byte sign_reg = (*reg) & 0x80;
	byte sign_value = value & 0x80;
	if (sign_result)
		flags->set_sign();
	if (result == 0)
		flags->set_zero();
	if ((result & 0b1111) < ((*reg) & 0b1111))
		flags->set_halfcarry();
	if (result < value)
		flags->set_carry();
	if (sign_result != sign_reg && sign_result != sign_value)
		flags->set_parityoverflow();
	(*reg) = result;
}

void z80_xor(byte* reg1, byte* reg2, FLAGS* flags)
{
	byte result = (*reg1) ^ (*reg2);
	byte sign_result = result & 0x80;
	byte sign_reg1 = (*reg1) & 0x80;
	byte sign_reg2 = (*reg2) & 0x80;
	if (sign_result)
		flags->set_sign();
	if (result == 0)
		flags->set_zero();
	if ((result & 0b1111) < ((*reg1) & 0b1111))
		flags->set_halfcarry();
	if (result < (*reg2))
		flags->set_carry();
	if (sign_result != sign_reg1 && sign_result != sign_reg2)
		flags->set_parityoverflow();
	(*reg1) = result;
}

void z80_xor(byte* reg, byte value, FLAGS* flags)
{
	byte result = (*reg) ^ value;
	byte sign_result = result & 0x80;
	byte sign_reg = (*reg) & 0x80;
	byte sign_value = value & 0x80;
	if (sign_result)
		flags->set_sign();
	if (result == 0)
		flags->set_zero();
	if ((result & 0b1111) < ((*reg) & 0b1111))
		flags->set_halfcarry();
	if (result < value)
		flags->set_carry();
	if (sign_result != sign_reg && sign_result != sign_value)
		flags->set_parityoverflow();
	(*reg) = result;
}
