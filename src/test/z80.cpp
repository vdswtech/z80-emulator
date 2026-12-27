#include "z80.h"
#include "gtest/gtest.h"
#include <gtest/gtest.h>

/*
 * Z80 FLAGS test
 */

TEST_F(Z80_INSTRUCT, set_flag_sign)
{
	instruction.flags.set_sign();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b10000000);
}

TEST_F(Z80_INSTRUCT, set_flag_zero)
{
	instruction.flags.set_zero();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b01000000);
}

TEST_F(Z80_INSTRUCT, set_flag_halfcarry)
{
	instruction.flags.set_halfcarry();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b00010000);
}

TEST_F(Z80_INSTRUCT, set_flag_parityoverflow)
{
	instruction.flags.set_parityoverflow();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b00000100);
}

TEST_F(Z80_INSTRUCT, set_flag_addsubtract)
{
	instruction.flags.set_addsubtract();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b00000010);
}

TEST_F(Z80_INSTRUCT, set_flag_carry)
{
	instruction.flags.set_carry();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b00000001);
}

TEST_F(Z80_INSTRUCT, set_flag_sign_zero)
{
	instruction.flags.set_sign();
	instruction.flags.set_zero();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b11000000);
}

TEST_F(Z80_INSTRUCT, set_flag_sign_halfcarry)
{
	instruction.flags.set_sign();
	instruction.flags.set_halfcarry();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b10010000);
}

TEST_F(Z80_INSTRUCT, set_flag_sign_parityoverflow)
{
	instruction.flags.set_sign();
	instruction.flags.set_parityoverflow();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b10000100);
}

TEST_F(Z80_INSTRUCT, set_flag_sign_addsubtract)
{
	instruction.flags.set_sign();
	instruction.flags.set_addsubtract();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b10000010);
}

TEST_F(Z80_INSTRUCT, set_flag_sign_carry)
{
	instruction.flags.set_sign();
	instruction.flags.set_carry();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b10000001);
}

TEST_F(Z80_INSTRUCT, set_flag_sign_zero_halfcarry)
{
	instruction.flags.set_sign();
	instruction.flags.set_zero();
	instruction.flags.set_halfcarry();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b11010000);
}

TEST_F(Z80_INSTRUCT, set_flag_sign_zero_parityoverflow)
{
	instruction.flags.set_sign();
	instruction.flags.set_zero();
	instruction.flags.set_parityoverflow();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b11000100);
}

TEST_F(Z80_INSTRUCT, set_flag_sign_zero_addsubtract)
{
	instruction.flags.set_sign();
	instruction.flags.set_zero();
	instruction.flags.set_addsubtract();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b11000010);
}

TEST_F(Z80_INSTRUCT, set_flag_sign_zero_carry)
{
	instruction.flags.set_sign();
	instruction.flags.set_zero();
	instruction.flags.set_carry();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b11000001);
}

TEST_F(Z80_INSTRUCT, set_flag_sign_zero_halfcarry_parityoverflow)
{
	instruction.flags.set_sign();
	instruction.flags.set_zero();
	instruction.flags.set_halfcarry();
	instruction.flags.set_parityoverflow();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b11010100);
}

TEST_F(Z80_INSTRUCT, set_flag_sign_zero_halfcarry_addsubtract)
{
	instruction.flags.set_sign();
	instruction.flags.set_zero();
	instruction.flags.set_halfcarry();
	instruction.flags.set_addsubtract();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b11010010);
}

TEST_F(Z80_INSTRUCT, set_flag_sign_zero_halfcarry_carry)
{
	instruction.flags.set_sign();
	instruction.flags.set_zero();
	instruction.flags.set_halfcarry();
	instruction.flags.set_carry();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b11010001);
}

TEST_F(Z80_INSTRUCT, set_flag_sign_zero_halfcarry_parityoverflow_addsubtract)
{
	instruction.flags.set_sign();
	instruction.flags.set_zero();
	instruction.flags.set_halfcarry();
	instruction.flags.set_parityoverflow();
	instruction.flags.set_addsubtract();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b11010110);
}

TEST_F(Z80_INSTRUCT, set_flag_sign_zero_halfcarry_parityoverflow_carry)
{
	instruction.flags.set_sign();
	instruction.flags.set_zero();
	instruction.flags.set_halfcarry();
	instruction.flags.set_parityoverflow();
	instruction.flags.set_carry();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b11010101);
}

TEST_F(Z80_INSTRUCT, set_flag_sign_all)
{
	instruction.flags.set_sign();
	instruction.flags.set_zero();
	instruction.flags.set_halfcarry();
	instruction.flags.set_parityoverflow();
	instruction.flags.set_addsubtract();
	instruction.flags.set_carry();
	instruction.set_flag(&f);
	EXPECT_EQ(f, 0b11010111);
}

/*
 * Test various commands in z80_commands.cpp
 */

TEST(COMMANDS, halt)
{
	bool running = true;
	z80_halt(&running);
	EXPECT_FALSE(running);
}

TEST_F(Z80_COMMANDS, ld_value)
{
	z80_ld_value(&reg1, 0x2A);
	EXPECT_EQ(reg1, 0x2A);
}

TEST_F(Z80_COMMANDS, ld_reg_to_reg)
{
	z80_ld_value(&reg1, 0x2A);
	z80_ld(&reg2, &reg1);
	EXPECT_EQ(reg2, 0x2A);
}

TEST_F(Z80_COMMANDS, ld_16_bit_value)
{
	z80_ld_value(&reg3, 0x4242);
	EXPECT_EQ(reg3, 0x4242);
}

TEST_F(Z80_COMMANDS, adc_no_carry)
{
	z80_ld_value(&reg1, 0x2A);
	z80_ld_value(&reg2, 0x2A);
	z80_adc(&reg1, &reg2, &flags);
	EXPECT_EQ(reg1, 0x54);
}

TEST_F(Z80_COMMANDS, adc_carry)
{
	z80_ld_value(&reg1, 0x2A);
	z80_ld_value(&reg2, 0x2A);
	flags.carry = true;
	z80_adc(&reg1, &reg2, &flags);
	EXPECT_EQ(reg1, 0x55);
}

TEST_F(Z80_COMMANDS, add_by_value)
{
	z80_ld_value(&reg1, 0x2A);
	z80_add(&reg1, 0x2A, &flags);
	EXPECT_EQ(reg1, 0x54);
}

TEST_F(Z80_COMMANDS, add_reg_to_reg)
{
	z80_ld_value(&reg1, 0x2A);
	z80_ld_value(&reg2, 0x2A);
	z80_add(&reg1, &reg2, &flags);
	EXPECT_EQ(reg1, 0x54);
}

TEST_F(Z80_COMMANDS, add_by_value_zero_flag_check)
{
	z80_ld_value(&reg1, 0xFF);
	z80_add(&reg1, 0x1, &flags);
	EXPECT_FALSE(flags.sign);
	EXPECT_TRUE(flags.zero);
	EXPECT_TRUE(flags.halfcarry);
	EXPECT_FALSE(flags.parityoverflow);
	EXPECT_FALSE(flags.addsubtract);
	EXPECT_TRUE(flags.carry);
}

TEST_F(Z80_COMMANDS, add_by_value_flag_check)
{
	z80_ld_value(&reg1, 0x2A);
	z80_add(&reg1, 0xFF, &flags);
	EXPECT_FALSE(flags.sign);
	EXPECT_FALSE(flags.zero);
	EXPECT_TRUE(flags.halfcarry);
	EXPECT_FALSE(flags.parityoverflow);
	EXPECT_FALSE(flags.addsubtract);
	EXPECT_TRUE(flags.carry);
}

TEST_F(Z80_COMMANDS, add_by_reg_zero_flag_check)
{
	z80_ld_value(&reg1, 0xFF);
	z80_ld_value(&reg2, 0x1);
	z80_add(&reg1, &reg2, &flags);
	EXPECT_FALSE(flags.sign);
	EXPECT_TRUE(flags.zero);
	EXPECT_TRUE(flags.halfcarry);
	EXPECT_FALSE(flags.parityoverflow);
	EXPECT_FALSE(flags.addsubtract);
	EXPECT_TRUE(flags.carry);
}

TEST_F(Z80_COMMANDS, add_by_reg_flag_check)
{
	z80_ld_value(&reg1, 0x2A);
	z80_ld_value(&reg2, 0xFF);
	z80_add(&reg1, &reg2, &flags);
	EXPECT_FALSE(flags.sign);
	EXPECT_FALSE(flags.zero);
	EXPECT_TRUE(flags.halfcarry);
	EXPECT_FALSE(flags.parityoverflow);
	EXPECT_FALSE(flags.addsubtract);
	EXPECT_TRUE(flags.carry);
}

TEST_F(Z80_COMMANDS, word_add_by_value)
{
	z80_ld_value(&reg3, 0x2A2A);
	z80_add_word(&reg3, 0x2A2A, &flags);
	EXPECT_EQ(reg3, 0x5454);
}

TEST_F(Z80_COMMANDS, wordd_add_two_reg)
{
	z80_ld_value(&reg3, 0x2A2A);
	z80_ld_value(&reg4, 0x2A2A);
	z80_add_word(&reg3, &reg4, &flags);
	EXPECT_EQ(reg3, 0x5454);
}

TEST_F(Z80_COMMANDS, add_by_value_word_zero_flag_check)
{
	z80_ld_value(&reg1, 0xFF);
	z80_add(&reg1, 0x1, &flags);
	EXPECT_FALSE(flags.sign);
	EXPECT_TRUE(flags.zero);
	EXPECT_TRUE(flags.halfcarry);
	EXPECT_FALSE(flags.parityoverflow);
	EXPECT_FALSE(flags.addsubtract);
	EXPECT_TRUE(flags.carry);
}

TEST_F(Z80_COMMANDS, add_by_value_word_flag_check)
{
	z80_ld_value(&reg1, 0x2A);
	z80_add(&reg1, 0xFF, &flags);
	EXPECT_FALSE(flags.sign);
	EXPECT_FALSE(flags.zero);
	EXPECT_TRUE(flags.halfcarry);
	EXPECT_FALSE(flags.parityoverflow);
	EXPECT_FALSE(flags.addsubtract);
	EXPECT_TRUE(flags.carry);
}

TEST_F(Z80_COMMANDS, add_by_reg_word_zero_flag_check)
{
	z80_ld_value(&reg1, 0xFF);
	z80_ld_value(&reg2, 0x1);
	z80_add(&reg1, &reg2, &flags);
	EXPECT_FALSE(flags.sign);
	EXPECT_TRUE(flags.zero);
	EXPECT_TRUE(flags.halfcarry);
	EXPECT_FALSE(flags.parityoverflow);
	EXPECT_FALSE(flags.addsubtract);
	EXPECT_TRUE(flags.carry);
}

TEST_F(Z80_COMMANDS, add_by_word_reg_flag_check)
{
	z80_ld_value(&reg1, 0x2A);
	z80_ld_value(&reg2, 0xFF);
	z80_add(&reg1, &reg2, &flags);
	EXPECT_FALSE(flags.sign);
	EXPECT_FALSE(flags.zero);
	EXPECT_TRUE(flags.halfcarry);
	EXPECT_FALSE(flags.parityoverflow);
	EXPECT_FALSE(flags.addsubtract);
	EXPECT_TRUE(flags.carry);
}

TEST_F(Z80_COMMANDS, flip_carry_true)
{
	z80_ccf(&flags);
	EXPECT_TRUE(flags.carry);
}

TEST_F(Z80_COMMANDS, flip_carry_false)
{
	flags.carry = true;
	z80_ccf(&flags);
	EXPECT_FALSE(flags.carry);
}

TEST_F(Z80_COMMANDS, cpl_mix)
{
	z80_ld_value(&reg1, 0x2A);
	z80_cpl(&reg1, &flags);
	EXPECT_EQ(reg1, 0xD5);
}

TEST_F(Z80_COMMANDS, cpl_ff)
{
	z80_ld_value(&reg1, 0xFF);
	z80_cpl(&reg1, &flags);
	EXPECT_EQ(reg1, 0x00);
}

TEST_F(Z80_COMMANDS, cpl_00)
{
	z80_ld_value(&reg1, 0x00);
	z80_cpl(&reg1, &flags);
	EXPECT_EQ(reg1, 0xFF);
}

TEST_F(Z80_COMMANDS, inc8)
{
	z80_ld_value(&reg1, 0x29);
	z80_inc8(&reg1, &flags);
	EXPECT_EQ(reg1, 0x2A);
}

TEST_F(Z80_COMMANDS, inc16_lower)
{
	reg3 = 0x0029;
	z80_inc16(&reg3);
	EXPECT_EQ(reg3, 0x002A);
}

TEST_F(Z80_COMMANDS, inc16_upper)
{
	reg3 = 0x2A00;
	z80_inc16(&reg3);
	EXPECT_EQ(reg3, 0x2A01);
}

TEST_F(Z80_COMMANDS, dec8)
{
	z80_ld_value(&reg1, 0x2B);
	z80_dec8(&reg1, &flags);
	EXPECT_EQ(reg1, 0x2A);
}

TEST_F(Z80_COMMANDS, dec16_lower)
{
	reg3 = 0x002B;
	z80_dec16(&reg3);
	EXPECT_EQ(reg3, 0x002A);
}

TEST_F(Z80_COMMANDS, dec16_upper)
{
	reg3 = 0x2B00;
	z80_dec16(&reg3);
	EXPECT_EQ(reg3, 0x2AFF);
}

TEST_F(Z80_COMMANDS, push_reg)
{
	sp = 10;
	z80_ld_value(&reg1, 0x48);
	z80_ld_value(&reg2, 0x42);
	z80_push(&sp, &reg1, &reg2, &mem);
	EXPECT_EQ(mem.read8(8), 0x42);
	EXPECT_EQ(mem.read8(9), 0x48);
	EXPECT_EQ(sp, 8);
}

TEST_F(Z80_COMMANDS, pop_reg)
{
	sp = 10;
	z80_ld_value(&reg1, 0x48);
	z80_ld_value(&reg2, 0x42);
	z80_pop(&sp, &reg1, &reg2, &mem);
	EXPECT_EQ(mem.read8(10), 0x48);
	EXPECT_EQ(mem.read8(11), 0x42);
	EXPECT_EQ(sp, 12);
}

TEST_F(Z80_COMMANDS, rlca_no_carry_bit0)
{
	z80_ld_value(&reg1, 0x8);
	z80_rlca(&reg1, &flags);
	EXPECT_FALSE(flags.carry);
	EXPECT_EQ(reg1, 0x10);
}

TEST_F(Z80_COMMANDS, rlca_no_carry_bit1)
{
	z80_ld_value(&reg1, 0x48);
	z80_rlca(&reg1, &flags);
	EXPECT_TRUE(flags.carry);
	EXPECT_EQ(reg1, 0x91);
}

TEST_F(Z80_COMMANDS, rlca_carry_bit0)
{
	z80_ld_value(&reg1, 0x8);
	flags.carry = true;
	z80_rlca(&reg1, &flags);
	EXPECT_FALSE(flags.carry);
	EXPECT_EQ(reg1, 0x10);
}

TEST_F(Z80_COMMANDS, rlca_carry_bit1)
{
	z80_ld_value(&reg1, 0x48);
	flags.carry = true;
	z80_rlca(&reg1, &flags);
	EXPECT_TRUE(flags.carry);
	EXPECT_EQ(reg1, 0x91);
}

TEST_F(Z80_COMMANDS, rla_no_carry_bit0)
{
	z80_ld_value(&reg1, 0x8);
	z80_rla(&reg1, &flags);
	EXPECT_FALSE(flags.carry);
	EXPECT_EQ(reg1, 0x10);
}

TEST_F(Z80_COMMANDS, rla_no_carry_bit1)
{
	z80_ld_value(&reg1, 0x48);
	z80_rla(&reg1, &flags);
	EXPECT_TRUE(flags.carry);
	EXPECT_EQ(reg1, 0x90);
}

TEST_F(Z80_COMMANDS, rla_carry_bit0)
{
	flags.carry = true;
	z80_ld_value(&reg1, 0x8);
	z80_rla(&reg1, &flags);
	EXPECT_FALSE(flags.carry);
	EXPECT_EQ(reg1, 0x11);
}

TEST_F(Z80_COMMANDS, rla_carry_bit1)
{
	flags.carry = true;
	z80_ld_value(&reg1, 0x48);
	z80_rla(&reg1, &flags);
	EXPECT_TRUE(flags.carry);
	EXPECT_EQ(reg1, 0x91);
}

TEST_F(Z80_COMMANDS, rrca_no_carry_bit0)
{
	z80_ld_value(&reg1, 0x8);
	z80_rrca(&reg1, &flags);
	EXPECT_FALSE(flags.carry);
	EXPECT_EQ(reg1, 0x4);
}

TEST_F(Z80_COMMANDS, rrca_no_carry_bit1)
{
	z80_ld_value(&reg1, 0x9);
	z80_rrca(&reg1, &flags);
	EXPECT_TRUE(flags.carry);
	EXPECT_EQ(reg1, 0x5);
}

TEST_F(Z80_COMMANDS, rrca_carry_bit0)
{
	z80_ld_value(&reg1, 0x8);
	flags.carry = true;
	z80_rrca(&reg1, &flags);
	EXPECT_FALSE(flags.carry);
	EXPECT_EQ(reg1, 0x4);
}

TEST_F(Z80_COMMANDS, rrca_carry_bit1)
{
	z80_ld_value(&reg1, 0x9);
	flags.carry = true;
	z80_rrca(&reg1, &flags);
	EXPECT_TRUE(flags.carry);
	EXPECT_EQ(reg1, 0x5);
}

TEST_F(Z80_COMMANDS, rra_no_carry_bit0)
{
	z80_ld_value(&reg1, 0x8);
	z80_rra(&reg1, &flags);
	EXPECT_FALSE(flags.carry);
	EXPECT_EQ(reg1, 0x4);
}

TEST_F(Z80_COMMANDS, rra_no_carry_bit1)
{
	z80_ld_value(&reg1, 0x9);
	z80_rra(&reg1, &flags);
	EXPECT_TRUE(flags.carry);
	EXPECT_EQ(reg1, 0x4);
}

TEST_F(Z80_COMMANDS, rra_carry_bit0)
{
	z80_ld_value(&reg1, 0x8);
	flags.carry = true;
	z80_rra(&reg1, &flags);
	EXPECT_FALSE(flags.carry);
	EXPECT_EQ(reg1, 0x5);
}

TEST_F(Z80_COMMANDS, rra_carry_bit1)
{
	z80_ld_value(&reg1, 0x9);
	flags.carry = true;
	z80_rra(&reg1, &flags);
	EXPECT_TRUE(flags.carry);
	EXPECT_EQ(reg1, 0x5);
}

TEST_F(Z80_COMMANDS, sbc_no_carry)
{
	z80_ld_value(&reg1, 0x2F);
	z80_ld_value(&reg2, 0x05);
	z80_sbc(&reg1, &reg2, &flags);
	EXPECT_EQ(reg1, 0x2A);
}

TEST_F(Z80_COMMANDS, sbc_carry)
{
	z80_ld_value(&reg1, 0x2F);
	z80_ld_value(&reg2, 0x05);
	flags.carry = true;
	z80_sbc(&reg1, &reg2, &flags);
	EXPECT_EQ(reg1, 0x29);
}

TEST_F(Z80_COMMANDS, scf)
{
	z80_scf(&flags);
	EXPECT_TRUE(flags.carry);
}

TEST_F(Z80_COMMANDS, sub_value)
{
	z80_ld_value(&reg1, 0x2F);
	z80_sub(&reg1, 0x05, &flags);
	EXPECT_EQ(reg1, 0x2A);
}

TEST_F(Z80_COMMANDS, sub_value_zero_flag)
{
	z80_ld_value(&reg1, 0x2A);
	z80_sub(&reg1, 0x2A, &flags);
	EXPECT_EQ(reg1, 0x0);
	EXPECT_TRUE(flags.zero);
}

TEST_F(Z80_COMMANDS, sub_reg)
{
	z80_ld_value(&reg1, 0x2F);
	z80_ld_value(&reg2, 0x05);
	z80_sub(&reg1, &reg2, &flags);
	EXPECT_EQ(reg1, 0x2A);
}

TEST_F(Z80_COMMANDS, sub_reg_zero_flag)
{
	z80_ld_value(&reg1, 0x2A);
	z80_ld_value(&reg2, 0x2A);
	z80_sub(&reg1, &reg2, &flags);
	EXPECT_EQ(reg1, 0x0);
	EXPECT_TRUE(flags.zero);
}

TEST_F(Z80_COMMANDS, ex)
{
	reg3 = 1, reg4 = 2;
	z80_ex(&reg3, &reg4);
	EXPECT_EQ(reg3, 2);
	EXPECT_EQ(reg4, 1);
}

TEST_F(Z80_COMMANDS, exx)
{
	word bc = 1, bc_p = 2, de = 3, de_p = 4, hl = 5, hl_p = 6;
	z80_exx(&bc, &bc_p, &de, &de_p, &hl, &hl_p);
	EXPECT_EQ(bc, 2);
	EXPECT_EQ(bc_p, 1);
	EXPECT_EQ(de, 4);
	EXPECT_EQ(de_p, 3);
	EXPECT_EQ(hl, 6);
	EXPECT_EQ(hl_p, 5);
}

TEST_F(Z80_COMMANDS, jp)
{
	pc = 0;
	z80_jp(&pc, 0x1234);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jp_reg)
{
	pc = 0;
	reg3 = 0x1234;
	z80_jp(&pc, &reg3);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jp_nz_zero_false)
{
	pc = 0;
	flags.zero = false;
	z80_jp(&pc, condition_t::nz, 0x1234);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jp_nz_zero_true)
{
	pc = 0x1234;
	flags.zero = true;
	z80_jp(&pc, condition_t::nz, 0x5678);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jp_z_zero_true)
{
	pc = 0;
	flags.zero = true;
	z80_jp(&pc, condition_t::z, 0x1234);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jp_z_zero_false)
{
	pc = 0x1234;
	flags.zero = false;
	z80_jp(&pc, condition_t::z, 0x5678);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jp_nc_carry_false)
{
	pc = 0;
	flags.carry = false;
	z80_jp(&pc, condition_t::nc, 0x1234);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jp_nc_carry_true)
{
	pc = 0x1234;
	flags.carry = true;
	z80_jp(&pc, condition_t::nc, 0x5678);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jp_c_carry_true)
{
	pc = 0;
	flags.carry = true;
	z80_jp(&pc, condition_t::c, 0x1234);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jp_c_carry_false)
{
	pc = 0x1234;
	flags.carry = false;
	z80_jp(&pc, condition_t::c, 0x5678);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jp_po_parityoverflow_false)
{
	pc = 0;
	flags.parityoverflow = false;
	z80_jp(&pc, condition_t::po, 0x1234);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jp_po_parityoverflow_true)
{
	pc = 0x1234;
	flags.parityoverflow = true;
	z80_jp(&pc, condition_t::po, 0x5678);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jp_pe_parityoverflow_true)
{
	pc = 0;
	flags.parityoverflow = true;
	z80_jp(&pc, condition_t::pe, 0x1234);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jp_pe_parityoverflow_false)
{
	pc = 0x1234;
	flags.parityoverflow = false;
	z80_jp(&pc, condition_t::pe, 0x5678);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jp_p_sign_false)
{
	pc = 0;
	flags.sign = false;
	z80_jp(&pc, condition_t::p, 0x1234);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jp_p_sign_true)
{
	pc = 0x1234;
	flags.sign = true;
	z80_jp(&pc, condition_t::p, 0x5678);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jp_m_sign_true)
{
	pc = 0;
	flags.sign = true;
	z80_jp(&pc, condition_t::m, 0x1234);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jp_m_sign_false)
{
	pc = 0x1234;
	flags.sign = false;
	z80_jp(&pc, condition_t::m, 0x5678);
	EXPECT_EQ(pc, 0x1234);
}

TEST_F(Z80_COMMANDS, jr)
{
	pc = 0;
	z80_jr(&pc, 2);
	EXPECT_EQ(pc, 4);
	z80_jr(&pc, -6);
	EXPECT_EQ(pc, 0);
}

TEST_F(Z80_COMMANDS, jr_nz_zero_false)
{
	pc = 0;
	flags.zero = false;
	z80_jr(&pc, condition_t::nz, 10, &flags);
	EXPECT_EQ(pc, 12);
}

TEST_F(Z80_COMMANDS, jr_nz_zero_true)
{
	pc = 12;
	flags.zero = true;
	z80_jr(&pc, condition_t::nz, 10, &flags);
	EXPECT_EQ(pc, 12);
}

TEST_F(Z80_COMMANDS, jr_z_zero_true)
{
	pc = 0;
	flags.zero = true;
	z80_jr(&pc, condition_t::z, 10, &flags);
	EXPECT_EQ(pc, 12);
}

TEST_F(Z80_COMMANDS, jr_z_zero_false)
{
	pc = 12;
	flags.zero = false;
	z80_jr(&pc, condition_t::z, 10, &flags);
	EXPECT_EQ(pc, 12);
}

TEST_F(Z80_COMMANDS, jr_nc_carry_false)
{
	pc = 0;
	flags.carry = false;
	z80_jr(&pc, condition_t::nc, 10, &flags);
	EXPECT_EQ(pc, 12);
}

TEST_F(Z80_COMMANDS, jr_nc_carry_true)
{
	pc = 12;
	flags.carry = true;
	z80_jr(&pc, condition_t::nc, 10, &flags);
	EXPECT_EQ(pc, 12);
}

TEST_F(Z80_COMMANDS, jr_c_carry_true)
{
	pc = 0;
	flags.carry = true;
	z80_jr(&pc, condition_t::c, 10, &flags);
	EXPECT_EQ(pc, 12);
}

TEST_F(Z80_COMMANDS, jr_c_carry_false)
{
	pc = 12;
	flags.carry = false;
	z80_jr(&pc, condition_t::c, 10, &flags);
	EXPECT_EQ(pc, 12);
}

TEST_F(Z80_COMMANDS, djnz_reg_zero)
{
	z80_ld_value(&reg1, 0x1);
	pc = 15;
	z80_djnz(&reg1, &pc, 15);
	EXPECT_EQ(pc, 15);
	EXPECT_EQ(reg1, 0x0);
}

TEST_F(Z80_COMMANDS, djnz_reg_not_zero)
{
	z80_ld_value(&reg1, 0x2A);
	pc = 15;
	z80_djnz(&reg1, &pc, 15);
	EXPECT_EQ(pc, 30);
	EXPECT_EQ(reg1, 0x29);
}

TEST_F(Z80_COMMANDS, ret)
{
	pc = 0x1234;
	sp = 0x100;
	mem.write16(0xFE, 0x5678);
	z80_ret(&pc, &sp, &mem);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0xFE);
}

TEST_F(Z80_COMMANDS, ret_nz_zero_false)
{
	pc = 0x1234;
	sp = 0x100;
	mem.write16(0xFE, 0x5678);
	mem.write16(0xFC, 0x1234);
	flags.zero = false;
	z80_ret(&pc, &sp, condition_t::nz, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0xFE);
}

TEST_F(Z80_COMMANDS, ret_nz_zero_true)
{
	pc = 0x5678;
	sp = 0xFE;
	mem.write16(0xFC, 0x1234);
	flags.zero = true;
	z80_ret(&pc, &sp, condition_t::nz, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0xFE);
}

TEST_F(Z80_COMMANDS, ret_z_zero_true)
{
	pc = 0x1234;
	sp = 0x100;
	mem.write16(0xFE, 0x5678);
	mem.write16(0xFC, 0x1234);
	flags.zero = true;
	z80_ret(&pc, &sp, condition_t::z, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0xFE);
}

TEST_F(Z80_COMMANDS, ret_z_zero_false)
{
	pc = 0x5678;
	sp = 0xFE;
	mem.write16(0xFC, 0x1234);
	flags.zero = false;
	z80_ret(&pc, &sp, condition_t::z, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0xFE);
}

TEST_F(Z80_COMMANDS, ret_nc_carry_false)
{
	pc = 0x1234;
	sp = 0x100;
	mem.write16(0xFE, 0x5678);
	mem.write16(0xFC, 0x1234);
	flags.carry = false;
	z80_ret(&pc, &sp, condition_t::nc, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0xFE);
}

TEST_F(Z80_COMMANDS, ret_nc_carry_true)
{
	pc = 0x5678;
	sp = 0xFE;
	mem.write16(0xFC, 0x1234);
	flags.carry = true;
	z80_ret(&pc, &sp, condition_t::nc, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0xFE);
}

TEST_F(Z80_COMMANDS, ret_c_carry_true)
{
	pc = 0x1234;
	sp = 0x100;
	mem.write16(0xFE, 0x5678);
	mem.write16(0xFC, 0x1234);
	flags.carry = true;
	z80_ret(&pc, &sp, condition_t::c, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0xFE);
}

TEST_F(Z80_COMMANDS, ret_c_carry_false)
{
	pc = 0x5678;
	sp = 0xFE;
	mem.write16(0xFC, 0x1234);
	flags.carry = false;
	z80_ret(&pc, &sp, condition_t::c, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0xFE);
}

TEST_F(Z80_COMMANDS, ret_po_parityoverflow_false)
{
	pc = 0x1234;
	sp = 0x100;
	mem.write16(0xFE, 0x5678);
	mem.write16(0xFC, 0x1234);
	flags.parityoverflow = false;
	z80_ret(&pc, &sp, condition_t::po, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0xFE);
}

TEST_F(Z80_COMMANDS, ret_po_parityoverflow_true)
{
	pc = 0x5678;
	sp = 0xFE;
	mem.write16(0xFC, 0x1234);
	flags.parityoverflow = true;
	z80_ret(&pc, &sp, condition_t::po, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0xFE);
}

TEST_F(Z80_COMMANDS, ret_pe_parityoverflow_true)
{
	pc = 0x1234;
	sp = 0x100;
	mem.write16(0xFE, 0x5678);
	mem.write16(0xFC, 0x1234);
	flags.parityoverflow = true;
	z80_ret(&pc, &sp, condition_t::pe, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0xFE);
}

TEST_F(Z80_COMMANDS, ret_pe_parityoverflow_false)
{
	pc = 0x5678;
	sp = 0xFE;
	mem.write16(0xFC, 0x1234);
	flags.parityoverflow = false;
	z80_ret(&pc, &sp, condition_t::pe, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0xFE);
}

TEST_F(Z80_COMMANDS, ret_p_sign_false)
{
	pc = 0x1234;
	sp = 0x100;
	mem.write16(0xFE, 0x5678);
	mem.write16(0xFC, 0x1234);
	flags.sign = false;
	z80_ret(&pc, &sp, condition_t::p, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0xFE);
}

TEST_F(Z80_COMMANDS, ret_p_sign_true)
{
	pc = 0x5678;
	sp = 0xFE;
	mem.write16(0xFC, 0x1234);
	flags.sign = true;
	z80_ret(&pc, &sp, condition_t::m, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0xFE);
}

TEST_F(Z80_COMMANDS, ret_m_sign_true)
{
	pc = 0x1234;
	sp = 0x100;
	mem.write16(0xFE, 0x5678);
	mem.write16(0xFC, 0x1234);
	flags.sign = true;
	z80_ret(&pc, &sp, condition_t::m, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0xFE);
}

TEST_F(Z80_COMMANDS, ret_m_sign_false)
{
	pc = 0x5678;
	sp = 0xFE;
	mem.write16(0xFC, 0x1234);
	flags.sign = false;
	z80_ret(&pc, &sp, condition_t::m, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0xFE);
}

TEST_F(Z80_COMMANDS, call)
{
	pc = 0x1234;
	sp = 0x100;
	z80_call(&pc, &sp, 0x5678, &mem);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0x102);
	EXPECT_EQ(mem.read16(0x102), 0x1234);
}

TEST_F(Z80_COMMANDS, call_nz_zero_false)
{
	pc = 0x1234;
	sp = 0x100;
	flags.zero = false;
	z80_call(&pc, &sp, condition_t::nz, 0x5678, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0x102);
	EXPECT_EQ(mem.read16(0x102), 0x1234+3);
}

TEST_F(Z80_COMMANDS, call_nz_zero_true)
{
	pc = 0x5678;
	sp = 0x102;
	flags.zero = true;
	z80_call(&pc, &sp, condition_t::nz, 0x1234, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0x102);
	EXPECT_EQ(mem.read16(0x102), 0x0000);
}

TEST_F(Z80_COMMANDS, call_z_zero_true)
{
	pc = 0x1234;
	sp = 0x100;
	flags.zero = true;
	z80_call(&pc, &sp, condition_t::z, 0x1234, &mem, &flags);
	EXPECT_EQ(pc, 0x1234);
	EXPECT_EQ(sp, 0x102);
	EXPECT_EQ(mem.read16(0x102), 0x1234+3);
}

TEST_F(Z80_COMMANDS, call_z_zero_false)
{
	pc = 0x5678;
	sp = 0x102;
	flags.zero = false;
	z80_call(&pc, &sp, condition_t::z, 0x5678, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0x102);
	EXPECT_EQ(mem.read16(0x102), 0x0000);
}

TEST_F(Z80_COMMANDS, call_nc_carry_false)
{
	pc = 0x1234;
	sp = 0x100;
	flags.carry = false;
	z80_call(&pc, &sp, condition_t::nc, 0x1234, &mem, &flags);
	EXPECT_EQ(pc, 0x1234);
	EXPECT_EQ(sp, 0x102);
	EXPECT_EQ(mem.read16(0x102), 0x1234+3);
}

TEST_F(Z80_COMMANDS, call_nc_carry_true)
{
	pc = 0x5678;
	sp = 0x102;
	flags.carry = true;
	z80_call(&pc, &sp, condition_t::nc, 0x5678, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0x102);
	EXPECT_EQ(mem.read16(0x102), 0x0000);
}

TEST_F(Z80_COMMANDS, call_c_carry_true)
{
	pc = 0x1234;
	sp = 0x100;
	flags.carry = true;
	z80_call(&pc, &sp, condition_t::c, 0x1234, &mem, &flags);
	EXPECT_EQ(pc, 0x1234);
	EXPECT_EQ(sp, 0x102);
	EXPECT_EQ(mem.read16(0x102), 0x1234+3);
}

TEST_F(Z80_COMMANDS, call_c_carry_false)
{
	pc = 0x5678;
	sp = 0x102;
	flags.carry = false;
	z80_call(&pc, &sp, condition_t::c, 0x5678, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0x102);
	EXPECT_EQ(mem.read16(0x102), 0x0000);
}

TEST_F(Z80_COMMANDS, call_po_parityoverflow_false)
{
	pc = 0x1234;
	sp = 0x100;
	flags.parityoverflow = false;
	z80_call(&pc, &sp, condition_t::po, 0x1234, &mem, &flags);
	EXPECT_EQ(pc, 0x1234);
	EXPECT_EQ(sp, 0x102);
	EXPECT_EQ(mem.read16(0x102), 0x1234+3);
}

TEST_F(Z80_COMMANDS, call_po_parityoverflow_true)
{
	pc = 0x5678;
	sp = 0x102;
	flags.parityoverflow = true;
	z80_call(&pc, &sp, condition_t::po, 0x5678, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0x102);
	EXPECT_EQ(mem.read16(0x102), 0x0000);
}

TEST_F(Z80_COMMANDS, call_pe_parityoverflow_true)
{
	pc = 0x1234;
	sp = 0x100;
	flags.parityoverflow = true;
	z80_call(&pc, &sp, condition_t::pe, 0x1234, &mem, &flags);
	EXPECT_EQ(pc, 0x1234);
	EXPECT_EQ(sp, 0x102);
	EXPECT_EQ(mem.read16(0x102), 0x1234+3);
}

TEST_F(Z80_COMMANDS, call_pe_parityoverflow_false)
{
	pc = 0x5678;
	sp = 0x102;
	flags.parityoverflow = false;
	z80_call(&pc, &sp, condition_t::pe, 0x5678, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0x102);
	EXPECT_EQ(mem.read16(0x102), 0x0000);
}

TEST_F(Z80_COMMANDS, call_p_sign_false)
{
	pc = 0x1234;
	sp = 0x100;
	flags.sign = false;
	z80_call(&pc, &sp, condition_t::p, 0x1234, &mem, &flags);
	EXPECT_EQ(pc, 0x1234);
	EXPECT_EQ(sp, 0x102);
	EXPECT_EQ(mem.read16(0x102), 0x1234+3);
}

TEST_F(Z80_COMMANDS, call_p_sign_true)
{
	pc = 0x5678;
	sp = 0x102;
	flags.sign = true;
	z80_call(&pc, &sp, condition_t::p, 0x5678, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0x102);
	EXPECT_EQ(mem.read16(0x102), 0x0000);
}

TEST_F(Z80_COMMANDS, call_m_sign_true)
{
	pc = 0x1234;
	sp = 0x100;
	flags.sign = true;
	z80_call(&pc, &sp, condition_t::m, 0x1234, &mem, &flags);
	EXPECT_EQ(pc, 0x1234);
	EXPECT_EQ(sp, 0x102);
	EXPECT_EQ(mem.read16(0x102), 0x1234+3);
}

TEST_F(Z80_COMMANDS, call_m_sign_false)
{
	pc = 0x5678;
	sp = 0x102;
	flags.sign = false;
	z80_call(&pc, &sp, condition_t::m, 0x5678, &mem, &flags);
	EXPECT_EQ(pc, 0x5678);
	EXPECT_EQ(sp, 0x102);
	EXPECT_EQ(mem.read16(0x102), 0x0000);
}

TEST_F(Z80_COMMANDS, reg1_and_reg2_same_value)
{
	z80_ld_value(&reg1, 0x2A);
	z80_ld_value(&reg2, 0x2A);
	z80_and(&reg1, reg2, &flags);
	EXPECT_EQ(reg1, 0x2A);
}

TEST_F(Z80_COMMANDS, reg1_and_reg2_diff_value)
{
	z80_ld_value(&reg1, 0x2A);
	z80_ld_value(&reg2, 0x4F);
	z80_and(&reg1, reg2, &flags);
	EXPECT_EQ(reg1, 0xA);
}

TEST_F(Z80_COMMANDS, reg1_and_value_same_value)
{
	z80_ld_value(&reg1, 0x2A);
	z80_and(&reg1, 0x2A, &flags);
	EXPECT_EQ(reg1, 0x2A);
}

TEST_F(Z80_COMMANDS, reg1_and_value_diff_value)
{
	z80_ld_value(&reg1, 0x2A);
	z80_and(&reg1, 0x4F, &flags);
	EXPECT_EQ(reg1, 0xA);
}

TEST_F(Z80_COMMANDS, reg1_or_reg2_same_value)
{
	z80_ld_value(&reg1, 0x2A);
	z80_ld_value(&reg2, 0x2A);
	z80_or(&reg1, reg2, &flags);
	EXPECT_EQ(reg1, 0x2A);
}

TEST_F(Z80_COMMANDS, reg1_or_reg2_diff_value)
{
	z80_ld_value(&reg1, 0x2A);
	z80_ld_value(&reg2, 0x4F);
	z80_or(&reg1, reg2, &flags);
	EXPECT_EQ(reg1, 0x6F);
}

TEST_F(Z80_COMMANDS, reg1_or_value_same_value)
{
	z80_ld_value(&reg1, 0x2A);
	z80_or(&reg1, 0x2A, &flags);
	EXPECT_EQ(reg1, 0x2A);
}

TEST_F(Z80_COMMANDS, reg1_or_value_diff_value)
{
	z80_ld_value(&reg1, 0x2A);
	z80_or(&reg1, 0x4F, &flags);
	EXPECT_EQ(reg1, 0x6F);
}

TEST_F(Z80_COMMANDS, reg1_xor_reg2_same_value)
{
	z80_ld_value(&reg1, 0x2A);
	z80_ld_value(&reg2, 0x2A);
	z80_xor(&reg1, reg2, &flags);
	EXPECT_EQ(reg1, 0x0);
}

TEST_F(Z80_COMMANDS, reg1_xor_reg2_diff_value)
{
	z80_ld_value(&reg1, 0x2A);
	z80_ld_value(&reg2, 0x4F);
	z80_xor(&reg1, reg2, &flags);
	EXPECT_EQ(reg1, 0x65);
}

TEST_F(Z80_COMMANDS, reg1_xor_value_same_value)
{
	z80_ld_value(&reg1, 0x2A);
	z80_xor(&reg1, 0x2A, &flags);
	EXPECT_EQ(reg1, 0x0);
}

TEST_F(Z80_COMMANDS, reg1_xor_value_diff_value)
{
	z80_ld_value(&reg1, 0x2A);
	z80_xor(&reg1, 0x4F, &flags);
	EXPECT_EQ(reg1, 0x65);
}

TEST_P(Z80_FLAG_COMMANDS, ret_cc)
{
	pc = 0;
	sp = 100;
	mem.write16(98, 0x1234);
	z80_ret(&pc, &sp, cc, &mem, &flags);
	if (condition_is_met)
	{
		EXPECT_EQ(pc, 0x1234);
		EXPECT_EQ(sp, 98);
	}
	else
	{
		assert(!condition_is_met);
		EXPECT_EQ(pc, 0);
		EXPECT_EQ(sp, 100);
	}
}

// todo: jp, jr, call
// for jr, skip the conditions po, pe, p, and m

INSTANTIATE_TEST_SUITE_P(condition_tests, Z80_FLAG_COMMANDS, testing::ValuesIn(cc_params));
