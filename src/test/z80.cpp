#include "z80.h"
#include "memory.h"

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
	EXPECT_FALSE(flags.halfcarry);
	EXPECT_FALSE(flags.parityoverflow);
	EXPECT_FALSE(flags.addsubtract);
	EXPECT_FALSE(flags.carry);
}

TEST_F(Z80_COMMANDS, add_by_value_flag_check)
{
	z80_ld_value(&reg1, 0x2A);
	z80_add(&reg1, 0xFF, &flags);
	EXPECT_FALSE(flags.sign);
	EXPECT_FALSE(flags.zero);
	EXPECT_FALSE(flags.halfcarry);
	EXPECT_TRUE(flags.parityoverflow);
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
	EXPECT_FALSE(flags.halfcarry);
	EXPECT_FALSE(flags.parityoverflow);
	EXPECT_FALSE(flags.addsubtract);
	EXPECT_FALSE(flags.carry);
}

TEST_F(Z80_COMMANDS, add_by_reg_flag_check)
{
	z80_ld_value(&reg1, 0x2A);
	z80_ld_value(&reg2, 0xFF);
	z80_add(&reg1, &reg2, &flags);
	EXPECT_FALSE(flags.sign);
	EXPECT_FALSE(flags.zero);
	EXPECT_FALSE(flags.halfcarry);
	EXPECT_TRUE(flags.parityoverflow);
	EXPECT_FALSE(flags.addsubtract);
	EXPECT_TRUE(flags.carry);
}

TEST_F(Z80_COMMANDS, inc8)
{
	z80_ld_value(&reg1, 0x29);
	z80_inc8(&reg1, &flags);
	EXPECT_EQ(reg1, 0x2A);
}

TEST_F(Z80_COMMANDS, inc16_lower)
{
	reg = 0x0029;
	z80_inc16(&reg, &flags);
	EXPECT_EQ(reg, 0x002A);
}

TEST_F(Z80_COMMANDS, inc16_upper)
{
	reg = 0x2A00;
	z80_inc16(&reg, &flags);
	EXPECT_EQ(reg, 0x2A01);
}

TEST_F(Z80_COMMANDS, dec8)
{
	z80_ld_value(&reg1, 0x2B);
	z80_dec8(&reg1, &flags);
	EXPECT_EQ(reg1, 0x2A);
}

TEST_F(Z80_COMMANDS, dec16_lower)
{
	reg = 0x002B;
	z80_dec16(&reg, &flags);
	EXPECT_EQ(reg, 0x002A);
}

TEST_F(Z80_COMMANDS, dec16_upper)
{
	reg = 0x2B00;
	z80_dec16(&reg, &flags);
	EXPECT_EQ(reg, 0x2AFF);
}
