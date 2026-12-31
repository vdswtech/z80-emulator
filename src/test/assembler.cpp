#include "assembler.h"
#include <format>
#include <gtest/gtest.h>
#include <sstream>

/**
 * Takes a bytes_t object and returns a string containing the hexadecimal representation of those bytes.
 * Ex. { 0xFD, 0x42 } => "FD42"
 *
 * @param bytes	The bytes object.
 * @return		A string that represents the hexadecimal representation of the bytes.
 */
std::string bytes_to_string(bytes_t& bytes)
{
	std::string output {};
	for (uint8_t byte : bytes)
	{
		output += std::format("{:02X}", byte);
	}
	return output;
}

/**
 * Determine if the instruction assembles to the given bytes. Reports a sensible error message when it doesn't.
 *
 * @param instruction	  The string representing the instruction.
 * @param bytes			  The assembler's output for the bytes that represent the instruction.
 * @param expected_bytes  What the assembler's output is supposed to be.
 * @return				  True if bytes == expected_bytes, and an error message if they aren't equal.
 */
testing::AssertionResult ExpectAssemblesTo(std::string_view data, bytes_t& bytes, bytes_t& expected_bytes)
{
	if (bytes == expected_bytes)
	{
		return testing::AssertionSuccess();
	}
	else
	{
		return testing::AssertionFailure()
			<< data << " assembles to " << bytes_to_string(bytes)
			<< ", expected " << bytes_to_string(expected_bytes);
	}
}

class AssemblerTest : public testing::Test
{
	protected:
		Memory memory {};
		Assembler assembler { Assembler(&memory) };

		/**
		 * Test if the given instruction assembles to the given bytes.
		 *
		 * @param instruction	  The string representing the instruction.
		 * @param expected_bytes  What the assembler's output is supposed to be.
		 */
		void InstructionAssembleTest(std::string_view instruction, bytes_t expected_bytes)
		{
			bytes_t bytes = assembler.encode_instruction(instruction);
			EXPECT_TRUE(
				ExpectAssemblesTo(
					instruction,
					bytes,
					expected_bytes
				)
			);
		}

		void ProgramAssembleTest(std::string program, bytes_t expected_bytes)
		{
			std::istringstream program_stream (program);
			bytes_t bytes = assembler.encode_program(program_stream);
			EXPECT_TRUE(
				ExpectAssemblesTo(
					program,
					bytes,
					expected_bytes
				)
			);
		}
};

TEST_F(AssemblerTest, no_operand_instructions)
{
	InstructionAssembleTest("nop", { 0x00 });
	InstructionAssembleTest("rlca", { 0x07 });
	InstructionAssembleTest("rrca", { 0x0F });
	InstructionAssembleTest("rla", { 0x17 });
	InstructionAssembleTest("rra", { 0x1F });
	InstructionAssembleTest("daa", { 0x27 });
	InstructionAssembleTest("cpl", { 0x2F });
	InstructionAssembleTest("scf", { 0x37 });
	InstructionAssembleTest("ccf", { 0x3F });
	InstructionAssembleTest("halt", { 0x76 });
	InstructionAssembleTest("ret", { 0xC9 });
	InstructionAssembleTest("exx", { 0xD9 });
	InstructionAssembleTest("di", { 0xF3 });
	InstructionAssembleTest("ei", { 0xFB });
	InstructionAssembleTest("neg", { 0xED, 0x44 });
	InstructionAssembleTest("retn", { 0xED, 0x45 });
	InstructionAssembleTest("reti", { 0xED, 0x4D });
	InstructionAssembleTest("rrd", { 0xED, 0x67 });
	InstructionAssembleTest("rld", { 0xED, 0x6F });
	InstructionAssembleTest("ldi", { 0xED, 0xA0 });
	InstructionAssembleTest("cpi", { 0xED, 0xA1 });
	InstructionAssembleTest("ini", { 0xED, 0xA2 });
	InstructionAssembleTest("outi", { 0xED, 0xA3 });
	InstructionAssembleTest("ldd", { 0xED, 0xA8 });
	InstructionAssembleTest("cpd", { 0xED, 0xA9 });
	InstructionAssembleTest("ind", { 0xED, 0xAA });
	InstructionAssembleTest("outd", { 0xED, 0xAB });
	InstructionAssembleTest("ldir", { 0xED, 0xB0 });
	InstructionAssembleTest("cpir", { 0xED, 0xB1 });
	InstructionAssembleTest("inir", { 0xED, 0xB2 });
	InstructionAssembleTest("outir", { 0xED, 0xB3 });
	InstructionAssembleTest("lddr", { 0xED, 0xB8 });
	InstructionAssembleTest("cpdr", { 0xED, 0xB9 });
	InstructionAssembleTest("indr", { 0xED, 0xBA });
	InstructionAssembleTest("outdr", { 0xED, 0xBB });
}

TEST_F(AssemblerTest, inc_reg8)
{
	InstructionAssembleTest("inc b", { 0x04 });
	InstructionAssembleTest("inc c", { 0x0C });
	InstructionAssembleTest("inc d", { 0x14 });
	InstructionAssembleTest("inc e", { 0x1C });
	InstructionAssembleTest("inc h", { 0x24 });
	InstructionAssembleTest("inc l", { 0x2C });
	InstructionAssembleTest("inc (hl)", { 0x34 });
	InstructionAssembleTest("inc a", { 0x3C });
}

TEST_F(AssemblerTest, inc_reg16)
{
	InstructionAssembleTest("inc bc", { 0x03 });
	InstructionAssembleTest("inc de", { 0x13 });
	InstructionAssembleTest("inc hl", { 0x23 });
	InstructionAssembleTest("inc sp", { 0x33 });
}

TEST_F(AssemblerTest, inc_ixiy)
{
	InstructionAssembleTest("inc ix", { 0xDD, 0x23 });
	InstructionAssembleTest("inc iy", { 0xFD, 0x23 });
}

TEST_F(AssemblerTest, inc_ixiy_indirect)
{
	InstructionAssembleTest("inc (ix)", { 0xDD, 0x34, 0x00 });
	InstructionAssembleTest("inc (iy)", { 0xFD, 0x34, 0x00 });
	InstructionAssembleTest("inc (ix+127)", { 0xDD, 0x34, 0x7F });
	InstructionAssembleTest("inc (iy-128)", { 0xFD, 0x34, 0x80 });
}

TEST_F(AssemblerTest, dec_reg8)
{
	InstructionAssembleTest("dec b", { 0x05 });
	InstructionAssembleTest("dec c", { 0x0D });
	InstructionAssembleTest("dec d", { 0x15 });
	InstructionAssembleTest("dec e", { 0x1D });
	InstructionAssembleTest("dec h", { 0x25 });
	InstructionAssembleTest("dec l", { 0x2D });
	InstructionAssembleTest("dec (hl)", { 0x35 });
	InstructionAssembleTest("dec a", { 0x3D });
}

TEST_F(AssemblerTest, dec_reg16)
{
	InstructionAssembleTest("dec bc", { 0x0B });
	InstructionAssembleTest("dec de", { 0x1B });
	InstructionAssembleTest("dec hl", { 0x2B });
	InstructionAssembleTest("dec sp", { 0x3B });
}

TEST_F(AssemblerTest, dec_ixiy)
{
	InstructionAssembleTest("dec ix", { 0xDD, 0x2B });
	InstructionAssembleTest("dec iy", { 0xFD, 0x2B });
}


TEST_F(AssemblerTest, dec_ixiy_indirect)
{
	InstructionAssembleTest("dec (ix)", { 0xDD, 0x35, 0x00 });
	InstructionAssembleTest("dec (iy)", { 0xFD, 0x35, 0x00 });
	InstructionAssembleTest("dec (ix+127)", { 0xDD, 0x35, 0x7F });
	InstructionAssembleTest("dec (iy-128)", { 0xFD, 0x35, 0x80 });
}

TEST_F(AssemblerTest, ld_hl)
{
	InstructionAssembleTest("ld sp, hl", { 0xF9 });
	InstructionAssembleTest("ld (1234h), hl", { 0x22, 0x34, 0x12 });
	InstructionAssembleTest("ld hl, (1234h)", { 0x2A, 0x34, 0x12 });
}

TEST_F(AssemblerTest, ld_a_special)
{
	InstructionAssembleTest("ld a, (bc)", { 0x0A });
	InstructionAssembleTest("ld a, (de)", { 0x1A });
	InstructionAssembleTest("ld a, i", { 0xED, 0x57 });
	InstructionAssembleTest("ld a, r", { 0xED, 0x5F });
	InstructionAssembleTest("ld (bc), a", { 0x02 });
	InstructionAssembleTest("ld (de), a", { 0x12 });
	InstructionAssembleTest("ld i, a", { 0xED, 0x47 });
	InstructionAssembleTest("ld r, a", { 0xED, 0x4F });
	InstructionAssembleTest("ld a, (1234h)", { 0x3A, 0x34, 0x12 });
	InstructionAssembleTest("ld (1234h), a", { 0x32, 0x34, 0x12 });
}

TEST_F(AssemblerTest, ld_r_rprime)
{
	InstructionAssembleTest("ld b, b",     { 0x40 });
	InstructionAssembleTest("ld b, c",     { 0x41 });
	InstructionAssembleTest("ld b, d",     { 0x42 });
	InstructionAssembleTest("ld b, e",     { 0x43 });
	InstructionAssembleTest("ld b, h",     { 0x44 });
	InstructionAssembleTest("ld b, l",     { 0x45 });
	InstructionAssembleTest("ld b, (hl)",  { 0x46 });
	InstructionAssembleTest("ld b, a",     { 0x47 });
	InstructionAssembleTest("ld c, b",     { 0x48 });
	InstructionAssembleTest("ld c, c",     { 0x49 });
	InstructionAssembleTest("ld c, d",     { 0x4A });
	InstructionAssembleTest("ld c, e",     { 0x4B });
	InstructionAssembleTest("ld c, h",     { 0x4C });
	InstructionAssembleTest("ld c, l",     { 0x4D });
	InstructionAssembleTest("ld c, (hl)",  { 0x4E });
	InstructionAssembleTest("ld c, a",     { 0x4F });
	InstructionAssembleTest("ld d, b",     { 0x50 });
	InstructionAssembleTest("ld d, c",     { 0x51 });
	InstructionAssembleTest("ld d, d",     { 0x52 });
	InstructionAssembleTest("ld d, e",     { 0x53 });
	InstructionAssembleTest("ld d, h",     { 0x54 });
	InstructionAssembleTest("ld d, l",     { 0x55 });
	InstructionAssembleTest("ld d, (hl)",  { 0x56 });
	InstructionAssembleTest("ld d, a",     { 0x57 });
	InstructionAssembleTest("ld e, b",     { 0x58 });
	InstructionAssembleTest("ld e, c",     { 0x59 });
	InstructionAssembleTest("ld e, d",     { 0x5A });
	InstructionAssembleTest("ld e, e",     { 0x5B });
	InstructionAssembleTest("ld e, h",     { 0x5C });
	InstructionAssembleTest("ld e, l",     { 0x5D });
	InstructionAssembleTest("ld e, (hl)",  { 0x5E });
	InstructionAssembleTest("ld e, a",     { 0x5F });
	InstructionAssembleTest("ld h, b",     { 0x60 });
	InstructionAssembleTest("ld h, c",     { 0x61 });
	InstructionAssembleTest("ld h, d",     { 0x62 });
	InstructionAssembleTest("ld h, e",     { 0x63 });
	InstructionAssembleTest("ld h, h",     { 0x64 });
	InstructionAssembleTest("ld h, l",     { 0x65 });
	InstructionAssembleTest("ld h, (hl)",  { 0x66 });
	InstructionAssembleTest("ld h, a",     { 0x67 });
	InstructionAssembleTest("ld l, b",     { 0x68 });
	InstructionAssembleTest("ld l, c",     { 0x69 });
	InstructionAssembleTest("ld l, d",     { 0x6A });
	InstructionAssembleTest("ld l, e",     { 0x6B });
	InstructionAssembleTest("ld l, h",     { 0x6C });
	InstructionAssembleTest("ld l, l",     { 0x6D });
	InstructionAssembleTest("ld l, (hl)",  { 0x6E });
	InstructionAssembleTest("ld l, a",     { 0x6F });
	InstructionAssembleTest("ld (hl), b",  { 0x70 });
	InstructionAssembleTest("ld (hl), c",  { 0x71 });
	InstructionAssembleTest("ld (hl), d",  { 0x72 });
	InstructionAssembleTest("ld (hl), e",  { 0x73 });
	InstructionAssembleTest("ld (hl), h",  { 0x74 });
	InstructionAssembleTest("ld (hl), l",  { 0x75 });
	// InstructionAssembleTest("halt",     { 0x76 });
	InstructionAssembleTest("ld (hl), a",  { 0x77 });
	InstructionAssembleTest("ld a, b",     { 0x78 });
	InstructionAssembleTest("ld a, c",     { 0x79 });
	InstructionAssembleTest("ld a, d",     { 0x7A });
	InstructionAssembleTest("ld a, e",     { 0x7B });
	InstructionAssembleTest("ld a, h",     { 0x7C });
	InstructionAssembleTest("ld a, l",     { 0x7D });
	InstructionAssembleTest("ld a, (hl)",  { 0x7E });
	InstructionAssembleTest("ld a, a",     { 0x7F });
}

TEST_F(AssemblerTest, ld_r_n)
{
	InstructionAssembleTest("ld b, 12h", { 0x06, 0x12 });
	InstructionAssembleTest("ld c, 12h", { 0x0E, 0x12 });
	InstructionAssembleTest("ld d, 12h", { 0x16, 0x12 });
	InstructionAssembleTest("ld e, 12h", { 0x1E, 0x12 });
	InstructionAssembleTest("ld h, 12h", { 0x26, 0x12 });
	InstructionAssembleTest("ld l, 12h", { 0x2E, 0x12 });
	InstructionAssembleTest("ld (hl), 12h", { 0x36, 0x12 });
	InstructionAssembleTest("ld a, 12h", { 0x3E, 0x12 });
}

TEST_F(AssemblerTest, ld_ixiy)
{
	InstructionAssembleTest("ld ix, 1234h", { 0xDD, 0x21, 0x34, 0x12 });
	InstructionAssembleTest("ld iy, 1234h", { 0xFD, 0x21, 0x34, 0x12 });

	InstructionAssembleTest("ld (1234h), ix", { 0xDD, 0x22, 0x34, 0x12 });
	InstructionAssembleTest("ld (1234h), iy", { 0xFD, 0x22, 0x34, 0x12 });

	InstructionAssembleTest("ld ix, (1234h)", { 0xDD, 0x2A, 0x34, 0x12 });
	InstructionAssembleTest("ld iy, (1234h)", { 0xFD, 0x2A, 0x34, 0x12 });

	InstructionAssembleTest("ld sp, ix", { 0xDD, 0xF9 });
	InstructionAssembleTest("ld sp, iy", { 0xFD, 0xF9 });
}

TEST_F(AssemblerTest, ld_ixiy_indirect)
{
	InstructionAssembleTest("ld b, (ix+1)", { 0xDD, 0x46, 0x01 });
	InstructionAssembleTest("ld c, (ix+1)", { 0xDD, 0x4E, 0x01 });
	InstructionAssembleTest("ld d, (ix+1)", { 0xDD, 0x56, 0x01 });
	InstructionAssembleTest("ld e, (ix+1)", { 0xDD, 0x5E, 0x01 });
	InstructionAssembleTest("ld h, (ix+1)", { 0xDD, 0x66, 0x01 });
	InstructionAssembleTest("ld l, (ix+1)", { 0xDD, 0x6E, 0x01 });
	InstructionAssembleTest("ld a, (ix+1)", { 0xDD, 0x7E, 0x01 });

	InstructionAssembleTest("ld b, (iy+1)", { 0xFD, 0x46, 0x01 });
	InstructionAssembleTest("ld c, (iy+1)", { 0xFD, 0x4E, 0x01 });
	InstructionAssembleTest("ld d, (iy+1)", { 0xFD, 0x56, 0x01 });
	InstructionAssembleTest("ld e, (iy+1)", { 0xFD, 0x5E, 0x01 });
	InstructionAssembleTest("ld h, (iy+1)", { 0xFD, 0x66, 0x01 });
	InstructionAssembleTest("ld l, (iy+1)", { 0xFD, 0x6E, 0x01 });
	InstructionAssembleTest("ld a, (iy+1)", { 0xFD, 0x7E, 0x01 });

	InstructionAssembleTest("ld (ix+1), b", { 0xDD, 0x70, 0x01 });
	InstructionAssembleTest("ld (ix+1), c", { 0xDD, 0x71, 0x01 });
	InstructionAssembleTest("ld (ix+1), d", { 0xDD, 0x72, 0x01 });
	InstructionAssembleTest("ld (ix+1), e", { 0xDD, 0x73, 0x01 });
	InstructionAssembleTest("ld (ix+1), h", { 0xDD, 0x74, 0x01 });
	InstructionAssembleTest("ld (ix+1), l", { 0xDD, 0x75, 0x01 });
	InstructionAssembleTest("ld (ix+1), a", { 0xDD, 0x77, 0x01 });

	InstructionAssembleTest("ld (iy+1), b", { 0xFD, 0x70, 0x01 });
	InstructionAssembleTest("ld (iy+1), c", { 0xFD, 0x71, 0x01 });
	InstructionAssembleTest("ld (iy+1), d", { 0xFD, 0x72, 0x01 });
	InstructionAssembleTest("ld (iy+1), e", { 0xFD, 0x73, 0x01 });
	InstructionAssembleTest("ld (iy+1), h", { 0xFD, 0x74, 0x01 });
	InstructionAssembleTest("ld (iy+1), l", { 0xFD, 0x75, 0x01 });
	InstructionAssembleTest("ld (iy+1), a", { 0xFD, 0x77, 0x01 });

	InstructionAssembleTest("ld (ix-1), 12h", { 0xDD, 0x36, 0xFF, 0x12 });
	InstructionAssembleTest("ld (iy-1), 12h", { 0xFD, 0x36, 0xFF, 0x12 });
}

TEST_F(AssemblerTest, ld_reg16)
{
	InstructionAssembleTest("ld bc, 1234h", { 0x01, 0x34, 0x12 });
	InstructionAssembleTest("ld de, 1234h", { 0x11, 0x34, 0x12 });
	InstructionAssembleTest("ld hl, 1234h", { 0x21, 0x34, 0x12 });
	InstructionAssembleTest("ld sp, 1234h", { 0x31, 0x34, 0x12 });

	InstructionAssembleTest("ld (1234h), bc", { 0xED, 0x43, 0x34, 0x12 });
	InstructionAssembleTest("ld (1234h), de", { 0xED, 0x53, 0x34, 0x12 });
	InstructionAssembleTest("ld (1234h), sp", { 0xED, 0x73, 0x34, 0x12 });

	InstructionAssembleTest("ld bc, (1234h)", { 0xED, 0x4B, 0x34, 0x12 });
	InstructionAssembleTest("ld de, (1234h)", { 0xED, 0x5B, 0x34, 0x12 });
	InstructionAssembleTest("ld sp, (1234h)", { 0xED, 0x7B, 0x34, 0x12 });

	// The below instructions technically can be assembled to the given bytes,
	// but in practice opcodes 0x22 & 0x2A are used instead.
	// InstructionAssembleTest("ld (1234h), hl", { 0xED, 0x63, 0x34, 0x12 });
	// InstructionAssembleTest("ld hl, (1234h)", { 0xED, 0x6B, 0x34, 0x12 });
}

TEST_F(AssemblerTest, arithmetic_reg8)
{
	InstructionAssembleTest("add a, b",    { 0x80 });
	InstructionAssembleTest("add a, c",    { 0x81 });
	InstructionAssembleTest("add a, d",    { 0x82 });
	InstructionAssembleTest("add a, e",    { 0x83 });
	InstructionAssembleTest("add a, h",    { 0x84 });
	InstructionAssembleTest("add a, l",    { 0x85 });
	InstructionAssembleTest("add a, (hl)", { 0x86 });
	InstructionAssembleTest("add a, a",    { 0x87 });

	InstructionAssembleTest("adc a, b",    { 0x88 });
	InstructionAssembleTest("adc a, c",    { 0x89 });
	InstructionAssembleTest("adc a, d",    { 0x8A });
	InstructionAssembleTest("adc a, e",    { 0x8B });
	InstructionAssembleTest("adc a, h",    { 0x8C });
	InstructionAssembleTest("adc a, l",    { 0x8D });
	InstructionAssembleTest("adc a, (hl)", { 0x8E });
	InstructionAssembleTest("adc a, a",    { 0x8F });

	InstructionAssembleTest("sub b",       { 0x90 });
	InstructionAssembleTest("sub c",       { 0x91 });
	InstructionAssembleTest("sub d",       { 0x92 });
	InstructionAssembleTest("sub e",       { 0x93 });
	InstructionAssembleTest("sub h",       { 0x94 });
	InstructionAssembleTest("sub l",       { 0x95 });
	InstructionAssembleTest("sub (hl)",    { 0x96 });
	InstructionAssembleTest("sub a",       { 0x97 });

	InstructionAssembleTest("sbc a, b",    { 0x98 });
	InstructionAssembleTest("sbc a, c",    { 0x99 });
	InstructionAssembleTest("sbc a, d",    { 0x9A });
	InstructionAssembleTest("sbc a, e",    { 0x9B });
	InstructionAssembleTest("sbc a, h",    { 0x9C });
	InstructionAssembleTest("sbc a, l",    { 0x9D });
	InstructionAssembleTest("sbc a, (hl)", { 0x9E });
	InstructionAssembleTest("sbc a, a",    { 0x9F });
}

TEST_F(AssemblerTest, arithmetic_ixiy_indirect)
{
	InstructionAssembleTest("add a, (ix+1)", { 0xDD, 0x86, 0x01 });
	InstructionAssembleTest("add a, (iy+1)", { 0xFD, 0x86, 0x01 });

	InstructionAssembleTest("adc a, (ix+1)", { 0xDD, 0x8E, 0x01 });
	InstructionAssembleTest("adc a, (iy+1)", { 0xFD, 0x8E, 0x01 });

	InstructionAssembleTest("sub (ix+1)", { 0xDD, 0x96, 0x01 });
	InstructionAssembleTest("sub (iy+1)", { 0xFD, 0x96, 0x01 });

	InstructionAssembleTest("sbc a, (ix+1)", { 0xDD, 0x9E, 0x01 });
	InstructionAssembleTest("sbc a, (iy+1)", { 0xFD, 0x9E, 0x01 });
}

TEST_F(AssemblerTest, bitwise_reg8)
{
	InstructionAssembleTest("and b",    { 0xA0 });
	InstructionAssembleTest("and c",    { 0xA1 });
	InstructionAssembleTest("and d",    { 0xA2 });
	InstructionAssembleTest("and e",    { 0xA3 });
	InstructionAssembleTest("and h",    { 0xA4 });
	InstructionAssembleTest("and l",    { 0xA5 });
	InstructionAssembleTest("and (hl)", { 0xA6 });
	InstructionAssembleTest("and a",    { 0xA7 });

	InstructionAssembleTest("xor b",    { 0xA8 });
	InstructionAssembleTest("xor c",    { 0xA9 });
	InstructionAssembleTest("xor d",    { 0xAA });
	InstructionAssembleTest("xor e",    { 0xAB });
	InstructionAssembleTest("xor h",    { 0xAC });
	InstructionAssembleTest("xor l",    { 0xAD });
	InstructionAssembleTest("xor (hl)", { 0xAE });
	InstructionAssembleTest("xor a",    { 0xAF });

	InstructionAssembleTest("or b",     { 0xB0 });
	InstructionAssembleTest("or c",     { 0xB1 });
	InstructionAssembleTest("or d",     { 0xB2 });
	InstructionAssembleTest("or e",     { 0xB3 });
	InstructionAssembleTest("or h",     { 0xB4 });
	InstructionAssembleTest("or l",     { 0xB5 });
	InstructionAssembleTest("or (hl)",  { 0xB6 });
	InstructionAssembleTest("or a",     { 0xB7 });

	InstructionAssembleTest("cp b",     { 0xB8 });
	InstructionAssembleTest("cp c",     { 0xB9 });
	InstructionAssembleTest("cp d",     { 0xBA });
	InstructionAssembleTest("cp e",     { 0xBB });
	InstructionAssembleTest("cp h",     { 0xBC });
	InstructionAssembleTest("cp l",     { 0xBD });
	InstructionAssembleTest("cp (hl)",  { 0xBE });
	InstructionAssembleTest("cp a",     { 0xBF });
}

TEST_F(AssemblerTest, bitwise_ixiy_indirect)
{
	InstructionAssembleTest("and (ix+1)", { 0xDD, 0xA6, 0x01 });
	InstructionAssembleTest("and (iy+1)", { 0xFD, 0xA6, 0x01 });

	InstructionAssembleTest("xor (ix+1)", { 0xDD, 0xAE, 0x01 });
	InstructionAssembleTest("xor (iy+1)", { 0xFD, 0xAE, 0x01 });

	InstructionAssembleTest("or (ix+1)", { 0xDD, 0xB6, 0x01 });
	InstructionAssembleTest("or (iy+1)", { 0xFD, 0xB6, 0x01 });

	InstructionAssembleTest("cp (ix+1)", { 0xDD, 0xBE, 0x01 });
	InstructionAssembleTest("cp (iy+1)", { 0xFD, 0xBE, 0x01 });
}

TEST_F(AssemblerTest, rotate_reg8)
{
	InstructionAssembleTest("rlc b",    { 0xCB, 0x00 });
	InstructionAssembleTest("rlc c",    { 0xCB, 0x01 });
	InstructionAssembleTest("rlc d",    { 0xCB, 0x02 });
	InstructionAssembleTest("rlc e",    { 0xCB, 0x03 });
	InstructionAssembleTest("rlc h",    { 0xCB, 0x04 });
	InstructionAssembleTest("rlc l",    { 0xCB, 0x05 });
	InstructionAssembleTest("rlc (hl)", { 0xCB, 0x06 });
	InstructionAssembleTest("rlc a",    { 0xCB, 0x07 });

	InstructionAssembleTest("rrc b",    { 0xCB, 0x08 });
	InstructionAssembleTest("rrc c",    { 0xCB, 0x09 });
	InstructionAssembleTest("rrc d",    { 0xCB, 0x0A });
	InstructionAssembleTest("rrc e",    { 0xCB, 0x0B });
	InstructionAssembleTest("rrc h",    { 0xCB, 0x0C });
	InstructionAssembleTest("rrc l",    { 0xCB, 0x0D });
	InstructionAssembleTest("rrc (hl)", { 0xCB, 0x0E });
	InstructionAssembleTest("rrc a",    { 0xCB, 0x0F });

	InstructionAssembleTest("rl b",     { 0xCB, 0x10 });
	InstructionAssembleTest("rl c",     { 0xCB, 0x11 });
	InstructionAssembleTest("rl d",     { 0xCB, 0x12 });
	InstructionAssembleTest("rl e",     { 0xCB, 0x13 });
	InstructionAssembleTest("rl h",     { 0xCB, 0x14 });
	InstructionAssembleTest("rl l",     { 0xCB, 0x15 });
	InstructionAssembleTest("rl (hl)",  { 0xCB, 0x16 });
	InstructionAssembleTest("rl a",     { 0xCB, 0x17 });

	InstructionAssembleTest("rr b",     { 0xCB, 0x18 });
	InstructionAssembleTest("rr c",     { 0xCB, 0x19 });
	InstructionAssembleTest("rr d",     { 0xCB, 0x1A });
	InstructionAssembleTest("rr e",     { 0xCB, 0x1B });
	InstructionAssembleTest("rr h",     { 0xCB, 0x1C });
	InstructionAssembleTest("rr l",     { 0xCB, 0x1D });
	InstructionAssembleTest("rr (hl)",  { 0xCB, 0x1E });
	InstructionAssembleTest("rr a",     { 0xCB, 0x1F });

	InstructionAssembleTest("sla b",    { 0xCB, 0x20 });
	InstructionAssembleTest("sla c",    { 0xCB, 0x21 });
	InstructionAssembleTest("sla d",    { 0xCB, 0x22 });
	InstructionAssembleTest("sla e",    { 0xCB, 0x23 });
	InstructionAssembleTest("sla h",    { 0xCB, 0x24 });
	InstructionAssembleTest("sla l",    { 0xCB, 0x25 });
	InstructionAssembleTest("sla (hl)", { 0xCB, 0x26 });
	InstructionAssembleTest("sla a",    { 0xCB, 0x27 });

	InstructionAssembleTest("sra b",    { 0xCB, 0x28 });
	InstructionAssembleTest("sra c",    { 0xCB, 0x29 });
	InstructionAssembleTest("sra d",    { 0xCB, 0x2A });
	InstructionAssembleTest("sra e",    { 0xCB, 0x2B });
	InstructionAssembleTest("sra h",    { 0xCB, 0x2C });
	InstructionAssembleTest("sra l",    { 0xCB, 0x2D });
	InstructionAssembleTest("sra (hl)", { 0xCB, 0x2E });
	InstructionAssembleTest("sra a",    { 0xCB, 0x2F });

	InstructionAssembleTest("srl b",    { 0xCB, 0x38 });
	InstructionAssembleTest("srl c",    { 0xCB, 0x39 });
	InstructionAssembleTest("srl d",    { 0xCB, 0x3A });
	InstructionAssembleTest("srl e",    { 0xCB, 0x3B });
	InstructionAssembleTest("srl h",    { 0xCB, 0x3C });
	InstructionAssembleTest("srl l",    { 0xCB, 0x3D });
	InstructionAssembleTest("srl (hl)", { 0xCB, 0x3E });
	InstructionAssembleTest("srl a",    { 0xCB, 0x3F });
}

TEST_F(AssemblerTest, rotate_ixiy_indirect)
{
	InstructionAssembleTest("rlc (ix+1)", { 0xDD, 0xCB, 0x06, 0x01 });
	InstructionAssembleTest("rlc (iy+1)", { 0xFD, 0xCB, 0x06, 0x01 });

	InstructionAssembleTest("rrc (ix+1)", { 0xDD, 0xCB, 0x0E, 0x01 });
	InstructionAssembleTest("rrc (iy+1)", { 0xFD, 0xCB, 0x0E, 0x01 });

	InstructionAssembleTest("rl (ix+1)", { 0xDD, 0xCB, 0x16, 0x01 });
	InstructionAssembleTest("rl (iy+1)", { 0xFD, 0xCB, 0x16, 0x01 });

	InstructionAssembleTest("rr (ix+1)", { 0xDD, 0xCB, 0x1E, 0x01 });
	InstructionAssembleTest("rr (iy+1)", { 0xFD, 0xCB, 0x1E, 0x01 });

	InstructionAssembleTest("sla (ix+1)", { 0xDD, 0xCB, 0x26, 0x01 });
	InstructionAssembleTest("sla (iy+1)", { 0xFD, 0xCB, 0x26, 0x01 });

	InstructionAssembleTest("sra (ix+1)", { 0xDD, 0xCB, 0x2E, 0x01 });
	InstructionAssembleTest("sra (iy+1)", { 0xFD, 0xCB, 0x2E, 0x01 });

	InstructionAssembleTest("srl (ix+1)", { 0xDD, 0xCB, 0x3E, 0x01 });
	InstructionAssembleTest("srl (iy+1)", { 0xFD, 0xCB, 0x3E, 0x01 });
}

TEST_F(AssemblerTest, bit_reg8)
{
	InstructionAssembleTest("bit 0, b",    { 0xCB, 0x40 });
	InstructionAssembleTest("bit 0, c",    { 0xCB, 0x41 });
	InstructionAssembleTest("bit 0, d",    { 0xCB, 0x42 });
	InstructionAssembleTest("bit 0, e",    { 0xCB, 0x43 });
	InstructionAssembleTest("bit 0, h",    { 0xCB, 0x44 });
	InstructionAssembleTest("bit 0, l",    { 0xCB, 0x45 });
	InstructionAssembleTest("bit 0, (hl)", { 0xCB, 0x46 });
	InstructionAssembleTest("bit 0, a",    { 0xCB, 0x47 });
	InstructionAssembleTest("bit 1, b",    { 0xCB, 0x48 });
	InstructionAssembleTest("bit 1, c",    { 0xCB, 0x49 });
	InstructionAssembleTest("bit 1, d",    { 0xCB, 0x4A });
	InstructionAssembleTest("bit 1, e",    { 0xCB, 0x4B });
	InstructionAssembleTest("bit 1, h",    { 0xCB, 0x4C });
	InstructionAssembleTest("bit 1, l",    { 0xCB, 0x4D });
	InstructionAssembleTest("bit 1, (hl)", { 0xCB, 0x4E });
	InstructionAssembleTest("bit 1, a",    { 0xCB, 0x4F });
	InstructionAssembleTest("bit 2, b",    { 0xCB, 0x50 });
	InstructionAssembleTest("bit 2, c",    { 0xCB, 0x51 });
	InstructionAssembleTest("bit 2, d",    { 0xCB, 0x52 });
	InstructionAssembleTest("bit 2, e",    { 0xCB, 0x53 });
	InstructionAssembleTest("bit 2, h",    { 0xCB, 0x54 });
	InstructionAssembleTest("bit 2, l",    { 0xCB, 0x55 });
	InstructionAssembleTest("bit 2, (hl)", { 0xCB, 0x56 });
	InstructionAssembleTest("bit 2, a",    { 0xCB, 0x57 });
	InstructionAssembleTest("bit 3, b",    { 0xCB, 0x58 });
	InstructionAssembleTest("bit 3, c",    { 0xCB, 0x59 });
	InstructionAssembleTest("bit 3, d",    { 0xCB, 0x5A });
	InstructionAssembleTest("bit 3, e",    { 0xCB, 0x5B });
	InstructionAssembleTest("bit 3, h",    { 0xCB, 0x5C });
	InstructionAssembleTest("bit 3, l",    { 0xCB, 0x5D });
	InstructionAssembleTest("bit 3, (hl)", { 0xCB, 0x5E });
	InstructionAssembleTest("bit 3, a",    { 0xCB, 0x5F });
	InstructionAssembleTest("bit 4, b",    { 0xCB, 0x60 });
	InstructionAssembleTest("bit 4, c",    { 0xCB, 0x61 });
	InstructionAssembleTest("bit 4, d",    { 0xCB, 0x62 });
	InstructionAssembleTest("bit 4, e",    { 0xCB, 0x63 });
	InstructionAssembleTest("bit 4, h",    { 0xCB, 0x64 });
	InstructionAssembleTest("bit 4, l",    { 0xCB, 0x65 });
	InstructionAssembleTest("bit 4, (hl)", { 0xCB, 0x66 });
	InstructionAssembleTest("bit 4, a",    { 0xCB, 0x67 });
	InstructionAssembleTest("bit 5, b",    { 0xCB, 0x68 });
	InstructionAssembleTest("bit 5, c",    { 0xCB, 0x69 });
	InstructionAssembleTest("bit 5, d",    { 0xCB, 0x6A });
	InstructionAssembleTest("bit 5, e",    { 0xCB, 0x6B });
	InstructionAssembleTest("bit 5, h",    { 0xCB, 0x6C });
	InstructionAssembleTest("bit 5, l",    { 0xCB, 0x6D });
	InstructionAssembleTest("bit 5, (hl)", { 0xCB, 0x6E });
	InstructionAssembleTest("bit 5, a",    { 0xCB, 0x6F });
	InstructionAssembleTest("bit 6, b",    { 0xCB, 0x70 });
	InstructionAssembleTest("bit 6, c",    { 0xCB, 0x71 });
	InstructionAssembleTest("bit 6, d",    { 0xCB, 0x72 });
	InstructionAssembleTest("bit 6, e",    { 0xCB, 0x73 });
	InstructionAssembleTest("bit 6, h",    { 0xCB, 0x74 });
	InstructionAssembleTest("bit 6, l",    { 0xCB, 0x75 });
	InstructionAssembleTest("bit 6, (hl)", { 0xCB, 0x76 });
	InstructionAssembleTest("bit 6, a",    { 0xCB, 0x77 });
	InstructionAssembleTest("bit 7, b",    { 0xCB, 0x78 });
	InstructionAssembleTest("bit 7, c",    { 0xCB, 0x79 });
	InstructionAssembleTest("bit 7, d",    { 0xCB, 0x7A });
	InstructionAssembleTest("bit 7, e",    { 0xCB, 0x7B });
	InstructionAssembleTest("bit 7, h",    { 0xCB, 0x7C });
	InstructionAssembleTest("bit 7, l",    { 0xCB, 0x7D });
	InstructionAssembleTest("bit 7, (hl)", { 0xCB, 0x7E });
	InstructionAssembleTest("bit 7, a",    { 0xCB, 0x7F });
}

TEST_F(AssemblerTest, res_reg8)
{
	InstructionAssembleTest("res 0, b",    { 0xCB, 0x80 });
	InstructionAssembleTest("res 0, c",    { 0xCB, 0x81 });
	InstructionAssembleTest("res 0, d",    { 0xCB, 0x82 });
	InstructionAssembleTest("res 0, e",    { 0xCB, 0x83 });
	InstructionAssembleTest("res 0, h",    { 0xCB, 0x84 });
	InstructionAssembleTest("res 0, l",    { 0xCB, 0x85 });
	InstructionAssembleTest("res 0, (hl)", { 0xCB, 0x86 });
	InstructionAssembleTest("res 0, a",    { 0xCB, 0x87 });
	InstructionAssembleTest("res 1, b",    { 0xCB, 0x88 });
	InstructionAssembleTest("res 1, c",    { 0xCB, 0x89 });
	InstructionAssembleTest("res 1, d",    { 0xCB, 0x8A });
	InstructionAssembleTest("res 1, e",    { 0xCB, 0x8B });
	InstructionAssembleTest("res 1, h",    { 0xCB, 0x8C });
	InstructionAssembleTest("res 1, l",    { 0xCB, 0x8D });
	InstructionAssembleTest("res 1, (hl)", { 0xCB, 0x8E });
	InstructionAssembleTest("res 1, a",    { 0xCB, 0x8F });
	InstructionAssembleTest("res 2, b",    { 0xCB, 0x90 });
	InstructionAssembleTest("res 2, c",    { 0xCB, 0x91 });
	InstructionAssembleTest("res 2, d",    { 0xCB, 0x92 });
	InstructionAssembleTest("res 2, e",    { 0xCB, 0x93 });
	InstructionAssembleTest("res 2, h",    { 0xCB, 0x94 });
	InstructionAssembleTest("res 2, l",    { 0xCB, 0x95 });
	InstructionAssembleTest("res 2, (hl)", { 0xCB, 0x96 });
	InstructionAssembleTest("res 2, a",    { 0xCB, 0x97 });
	InstructionAssembleTest("res 3, b",    { 0xCB, 0x98 });
	InstructionAssembleTest("res 3, c",    { 0xCB, 0x99 });
	InstructionAssembleTest("res 3, d",    { 0xCB, 0x9A });
	InstructionAssembleTest("res 3, e",    { 0xCB, 0x9B });
	InstructionAssembleTest("res 3, h",    { 0xCB, 0x9C });
	InstructionAssembleTest("res 3, l",    { 0xCB, 0x9D });
	InstructionAssembleTest("res 3, (hl)", { 0xCB, 0x9E });
	InstructionAssembleTest("res 3, a",    { 0xCB, 0x9F });
	InstructionAssembleTest("res 4, b",    { 0xCB, 0xA0 });
	InstructionAssembleTest("res 4, c",    { 0xCB, 0xA1 });
	InstructionAssembleTest("res 4, d",    { 0xCB, 0xA2 });
	InstructionAssembleTest("res 4, e",    { 0xCB, 0xA3 });
	InstructionAssembleTest("res 4, h",    { 0xCB, 0xA4 });
	InstructionAssembleTest("res 4, l",    { 0xCB, 0xA5 });
	InstructionAssembleTest("res 4, (hl)", { 0xCB, 0xA6 });
	InstructionAssembleTest("res 4, a",    { 0xCB, 0xA7 });
	InstructionAssembleTest("res 5, b",    { 0xCB, 0xA8 });
	InstructionAssembleTest("res 5, c",    { 0xCB, 0xA9 });
	InstructionAssembleTest("res 5, d",    { 0xCB, 0xAA });
	InstructionAssembleTest("res 5, e",    { 0xCB, 0xAB });
	InstructionAssembleTest("res 5, h",    { 0xCB, 0xAC });
	InstructionAssembleTest("res 5, l",    { 0xCB, 0xAD });
	InstructionAssembleTest("res 5, (hl)", { 0xCB, 0xAE });
	InstructionAssembleTest("res 5, a",    { 0xCB, 0xAF });
	InstructionAssembleTest("res 6, b",    { 0xCB, 0xB0 });
	InstructionAssembleTest("res 6, c",    { 0xCB, 0xB1 });
	InstructionAssembleTest("res 6, d",    { 0xCB, 0xB2 });
	InstructionAssembleTest("res 6, e",    { 0xCB, 0xB3 });
	InstructionAssembleTest("res 6, h",    { 0xCB, 0xB4 });
	InstructionAssembleTest("res 6, l",    { 0xCB, 0xB5 });
	InstructionAssembleTest("res 6, (hl)", { 0xCB, 0xB6 });
	InstructionAssembleTest("res 6, a",    { 0xCB, 0xB7 });
	InstructionAssembleTest("res 7, b",    { 0xCB, 0xB8 });
	InstructionAssembleTest("res 7, c",    { 0xCB, 0xB9 });
	InstructionAssembleTest("res 7, d",    { 0xCB, 0xBA });
	InstructionAssembleTest("res 7, e",    { 0xCB, 0xBB });
	InstructionAssembleTest("res 7, h",    { 0xCB, 0xBC });
	InstructionAssembleTest("res 7, l",    { 0xCB, 0xBD });
	InstructionAssembleTest("res 7, (hl)", { 0xCB, 0xBE });
	InstructionAssembleTest("res 7, a",    { 0xCB, 0xBF });
}

TEST_F(AssemblerTest, set_reg8)
{
	InstructionAssembleTest("set 0, b",    { 0xCB, 0xC0 });
	InstructionAssembleTest("set 0, c",    { 0xCB, 0xC1 });
	InstructionAssembleTest("set 0, d",    { 0xCB, 0xC2 });
	InstructionAssembleTest("set 0, e",    { 0xCB, 0xC3 });
	InstructionAssembleTest("set 0, h",    { 0xCB, 0xC4 });
	InstructionAssembleTest("set 0, l",    { 0xCB, 0xC5 });
	InstructionAssembleTest("set 0, (hl)", { 0xCB, 0xC6 });
	InstructionAssembleTest("set 0, a",    { 0xCB, 0xC7 });
	InstructionAssembleTest("set 1, b",    { 0xCB, 0xC8 });
	InstructionAssembleTest("set 1, c",    { 0xCB, 0xC9 });
	InstructionAssembleTest("set 1, d",    { 0xCB, 0xCA });
	InstructionAssembleTest("set 1, e",    { 0xCB, 0xCB });
	InstructionAssembleTest("set 1, h",    { 0xCB, 0xCC });
	InstructionAssembleTest("set 1, l",    { 0xCB, 0xCD });
	InstructionAssembleTest("set 1, (hl)", { 0xCB, 0xCE });
	InstructionAssembleTest("set 1, a",    { 0xCB, 0xCF });
	InstructionAssembleTest("set 2, b",    { 0xCB, 0xD0 });
	InstructionAssembleTest("set 2, c",    { 0xCB, 0xD1 });
	InstructionAssembleTest("set 2, d",    { 0xCB, 0xD2 });
	InstructionAssembleTest("set 2, e",    { 0xCB, 0xD3 });
	InstructionAssembleTest("set 2, h",    { 0xCB, 0xD4 });
	InstructionAssembleTest("set 2, l",    { 0xCB, 0xD5 });
	InstructionAssembleTest("set 2, (hl)", { 0xCB, 0xD6 });
	InstructionAssembleTest("set 2, a",    { 0xCB, 0xD7 });
	InstructionAssembleTest("set 3, b",    { 0xCB, 0xD8 });
	InstructionAssembleTest("set 3, c",    { 0xCB, 0xD9 });
	InstructionAssembleTest("set 3, d",    { 0xCB, 0xDA });
	InstructionAssembleTest("set 3, e",    { 0xCB, 0xDB });
	InstructionAssembleTest("set 3, h",    { 0xCB, 0xDC });
	InstructionAssembleTest("set 3, l",    { 0xCB, 0xDD });
	InstructionAssembleTest("set 3, (hl)", { 0xCB, 0xDE });
	InstructionAssembleTest("set 3, a",    { 0xCB, 0xDF });
	InstructionAssembleTest("set 4, b",    { 0xCB, 0xE0 });
	InstructionAssembleTest("set 4, c",    { 0xCB, 0xE1 });
	InstructionAssembleTest("set 4, d",    { 0xCB, 0xE2 });
	InstructionAssembleTest("set 4, e",    { 0xCB, 0xE3 });
	InstructionAssembleTest("set 4, h",    { 0xCB, 0xE4 });
	InstructionAssembleTest("set 4, l",    { 0xCB, 0xE5 });
	InstructionAssembleTest("set 4, (hl)", { 0xCB, 0xE6 });
	InstructionAssembleTest("set 4, a",    { 0xCB, 0xE7 });
	InstructionAssembleTest("set 5, b",    { 0xCB, 0xE8 });
	InstructionAssembleTest("set 5, c",    { 0xCB, 0xE9 });
	InstructionAssembleTest("set 5, d",    { 0xCB, 0xEA });
	InstructionAssembleTest("set 5, e",    { 0xCB, 0xEB });
	InstructionAssembleTest("set 5, h",    { 0xCB, 0xEC });
	InstructionAssembleTest("set 5, l",    { 0xCB, 0xED });
	InstructionAssembleTest("set 5, (hl)", { 0xCB, 0xEE });
	InstructionAssembleTest("set 5, a",    { 0xCB, 0xEF });
	InstructionAssembleTest("set 6, b",    { 0xCB, 0xF0 });
	InstructionAssembleTest("set 6, c",    { 0xCB, 0xF1 });
	InstructionAssembleTest("set 6, d",    { 0xCB, 0xF2 });
	InstructionAssembleTest("set 6, e",    { 0xCB, 0xF3 });
	InstructionAssembleTest("set 6, h",    { 0xCB, 0xF4 });
	InstructionAssembleTest("set 6, l",    { 0xCB, 0xF5 });
	InstructionAssembleTest("set 6, (hl)", { 0xCB, 0xF6 });
	InstructionAssembleTest("set 6, a",    { 0xCB, 0xF7 });
	InstructionAssembleTest("set 7, b",    { 0xCB, 0xF8 });
	InstructionAssembleTest("set 7, c",    { 0xCB, 0xF9 });
	InstructionAssembleTest("set 7, d",    { 0xCB, 0xFA });
	InstructionAssembleTest("set 7, e",    { 0xCB, 0xFB });
	InstructionAssembleTest("set 7, h",    { 0xCB, 0xFC });
	InstructionAssembleTest("set 7, l",    { 0xCB, 0xFD });
	InstructionAssembleTest("set 7, (hl)", { 0xCB, 0xFE });
	InstructionAssembleTest("set 7, a",    { 0xCB, 0xFF });
}


TEST_F(AssemblerTest, bit_ixiy_indirect)
{
	InstructionAssembleTest("bit 0, (ix+1)", { 0xDD, 0xCB, 0x46, 0x01 });
	InstructionAssembleTest("bit 1, (ix+1)", { 0xDD, 0xCB, 0x4E, 0x01 });
	InstructionAssembleTest("bit 2, (ix+1)", { 0xDD, 0xCB, 0x56, 0x01 });
	InstructionAssembleTest("bit 3, (ix+1)", { 0xDD, 0xCB, 0x5E, 0x01 });
	InstructionAssembleTest("bit 4, (ix+1)", { 0xDD, 0xCB, 0x66, 0x01 });
	InstructionAssembleTest("bit 5, (ix+1)", { 0xDD, 0xCB, 0x6E, 0x01 });
	InstructionAssembleTest("bit 6, (ix+1)", { 0xDD, 0xCB, 0x76, 0x01 });
	InstructionAssembleTest("bit 7, (ix+1)", { 0xDD, 0xCB, 0x7E, 0x01 });

	InstructionAssembleTest("bit 0, (iy+1)", { 0xFD, 0xCB, 0x46, 0x01 });
	InstructionAssembleTest("bit 1, (iy+1)", { 0xFD, 0xCB, 0x4E, 0x01 });
	InstructionAssembleTest("bit 2, (iy+1)", { 0xFD, 0xCB, 0x56, 0x01 });
	InstructionAssembleTest("bit 3, (iy+1)", { 0xFD, 0xCB, 0x5E, 0x01 });
	InstructionAssembleTest("bit 4, (iy+1)", { 0xFD, 0xCB, 0x66, 0x01 });
	InstructionAssembleTest("bit 5, (iy+1)", { 0xFD, 0xCB, 0x6E, 0x01 });
	InstructionAssembleTest("bit 6, (iy+1)", { 0xFD, 0xCB, 0x76, 0x01 });
	InstructionAssembleTest("bit 7, (iy+1)", { 0xFD, 0xCB, 0x7E, 0x01 });
}

TEST_F(AssemblerTest, res_ixiy_indirect)
{
	InstructionAssembleTest("res 0, (ix+1)", { 0xDD, 0xCB, 0x86, 0x01 });
	InstructionAssembleTest("res 1, (ix+1)", { 0xDD, 0xCB, 0x8E, 0x01 });
	InstructionAssembleTest("res 2, (ix+1)", { 0xDD, 0xCB, 0x96, 0x01 });
	InstructionAssembleTest("res 3, (ix+1)", { 0xDD, 0xCB, 0x9E, 0x01 });
	InstructionAssembleTest("res 4, (ix+1)", { 0xDD, 0xCB, 0xA6, 0x01 });
	InstructionAssembleTest("res 5, (ix+1)", { 0xDD, 0xCB, 0xAE, 0x01 });
	InstructionAssembleTest("res 6, (ix+1)", { 0xDD, 0xCB, 0xB6, 0x01 });
	InstructionAssembleTest("res 7, (ix+1)", { 0xDD, 0xCB, 0xBE, 0x01 });

	InstructionAssembleTest("res 0, (iy+1)", { 0xFD, 0xCB, 0x86, 0x01 });
	InstructionAssembleTest("res 1, (iy+1)", { 0xFD, 0xCB, 0x8E, 0x01 });
	InstructionAssembleTest("res 2, (iy+1)", { 0xFD, 0xCB, 0x96, 0x01 });
	InstructionAssembleTest("res 3, (iy+1)", { 0xFD, 0xCB, 0x9E, 0x01 });
	InstructionAssembleTest("res 4, (iy+1)", { 0xFD, 0xCB, 0xA6, 0x01 });
	InstructionAssembleTest("res 5, (iy+1)", { 0xFD, 0xCB, 0xAE, 0x01 });
	InstructionAssembleTest("res 6, (iy+1)", { 0xFD, 0xCB, 0xB6, 0x01 });
	InstructionAssembleTest("res 7, (iy+1)", { 0xFD, 0xCB, 0xBE, 0x01 });
}

TEST_F(AssemblerTest, set_ixiy_indirect)
{
	InstructionAssembleTest("set 0, (ix+1)", { 0xDD, 0xCB, 0xC6, 0x01 });
	InstructionAssembleTest("set 1, (ix+1)", { 0xDD, 0xCB, 0xCE, 0x01 });
	InstructionAssembleTest("set 2, (ix+1)", { 0xDD, 0xCB, 0xD6, 0x01 });
	InstructionAssembleTest("set 3, (ix+1)", { 0xDD, 0xCB, 0xDE, 0x01 });
	InstructionAssembleTest("set 4, (ix+1)", { 0xDD, 0xCB, 0xE6, 0x01 });
	InstructionAssembleTest("set 5, (ix+1)", { 0xDD, 0xCB, 0xEE, 0x01 });
	InstructionAssembleTest("set 6, (ix+1)", { 0xDD, 0xCB, 0xF6, 0x01 });
	InstructionAssembleTest("set 7, (ix+1)", { 0xDD, 0xCB, 0xFE, 0x01 });

	InstructionAssembleTest("set 0, (iy+1)", { 0xFD, 0xCB, 0xC6, 0x01 });
	InstructionAssembleTest("set 1, (iy+1)", { 0xFD, 0xCB, 0xCE, 0x01 });
	InstructionAssembleTest("set 2, (iy+1)", { 0xFD, 0xCB, 0xD6, 0x01 });
	InstructionAssembleTest("set 3, (iy+1)", { 0xFD, 0xCB, 0xDE, 0x01 });
	InstructionAssembleTest("set 4, (iy+1)", { 0xFD, 0xCB, 0xE6, 0x01 });
	InstructionAssembleTest("set 5, (iy+1)", { 0xFD, 0xCB, 0xEE, 0x01 });
	InstructionAssembleTest("set 6, (iy+1)", { 0xFD, 0xCB, 0xF6, 0x01 });
	InstructionAssembleTest("set 7, (iy+1)", { 0xFD, 0xCB, 0xFE, 0x01 });
}

TEST_F(AssemblerTest, djnz_e)
{
	InstructionAssembleTest("djnz 2", { 0x10, 0x00 });
	InstructionAssembleTest("djnz -2", { 0x10, 0xFC });
}

TEST_F(AssemblerTest, jr_e)
{
	InstructionAssembleTest("jr 2", { 0x18, 0x00 });
	InstructionAssembleTest("jr -2", { 0x18, 0xFC });
}

TEST_F(AssemblerTest, jr_c_e)
{
	InstructionAssembleTest("jr nz, 2",  { 0x20, 0x00 });
	InstructionAssembleTest("jr nz, -2", { 0x20, 0xFC });
	InstructionAssembleTest("jr z, 2",   { 0x28, 0x00 });
	InstructionAssembleTest("jr z, -2",  { 0x28, 0xFC });
	InstructionAssembleTest("jr nc, 2",  { 0x30, 0x00 });
	InstructionAssembleTest("jr nc, -2", { 0x30, 0xFC });
	InstructionAssembleTest("jr c, 2",   { 0x38, 0x00 });
	InstructionAssembleTest("jr c, -2",  { 0x38, 0xFC });
}

TEST_F(AssemblerTest, jp_nn)
{
	InstructionAssembleTest("jp 1234h", { 0xC3, 0x34, 0x12 });
}

TEST_F(AssemblerTest, jp_cc_nn)
{
	InstructionAssembleTest("jp nz, 1234h", { 0xC2, 0x34, 0x12 });
	InstructionAssembleTest("jp z, 1234h",  { 0xCA, 0x34, 0x12 });
	InstructionAssembleTest("jp nc, 1234h", { 0xD2, 0x34, 0x12 });
	InstructionAssembleTest("jp c, 1234h",  { 0xDA, 0x34, 0x12 });
	InstructionAssembleTest("jp po, 1234h", { 0xE2, 0x34, 0x12 });
	InstructionAssembleTest("jp pe, 1234h", { 0xEA, 0x34, 0x12 });
	InstructionAssembleTest("jp p, 1234h",  { 0xF2, 0x34, 0x12 });
	InstructionAssembleTest("jp m, 1234h",  { 0xFA, 0x34, 0x12 });
}

TEST_F(AssemblerTest, call_nn)
{
	InstructionAssembleTest("call 1234h", { 0xCD, 0x34, 0x12 });
}

TEST_F(AssemblerTest, call_cc_nn)
{
	InstructionAssembleTest("call nz, 1234h", { 0xC4, 0x34, 0x12 });
	InstructionAssembleTest("call z, 1234h",  { 0xCC, 0x34, 0x12 });
	InstructionAssembleTest("call nc, 1234h", { 0xD4, 0x34, 0x12 });
	InstructionAssembleTest("call c, 1234h",  { 0xDC, 0x34, 0x12 });
	InstructionAssembleTest("call po, 1234h", { 0xE4, 0x34, 0x12 });
	InstructionAssembleTest("call pe, 1234h", { 0xEC, 0x34, 0x12 });
	InstructionAssembleTest("call p, 1234h",  { 0xF4, 0x34, 0x12 });
	InstructionAssembleTest("call m, 1234h",  { 0xFC, 0x34, 0x12 });
}

TEST_F(AssemblerTest, basic_program)
{
	ProgramAssembleTest(
		"ld a, 1\n"
		"ld b, 2\n",
		{ 0x3E, 0x01,
		  0x06, 0x02 }
	);
}

TEST_F(AssemblerTest, comment_program)
{
	ProgramAssembleTest(
		"; only comment line\n"
		"ld a, 1 ; comment 1\n"
		"ld b, 2 ; comment 2\n",
		{ 0x3E, 0x01,
		  0x06, 0x02 }
	);
}

TEST_F(AssemblerTest, empty_line_program)
{
	ProgramAssembleTest(
		"\n"
		"ld a, 1\n"
		"\n"
		"ld b, 2\n"
		"\n",
		{ 0x3E, 0x01,
		  0x06, 0x02 }
	);
}

TEST_F(AssemblerTest, whitespace_program)
{
	ProgramAssembleTest(
		"    ld a, 1     \n"
		"\tld b, 2\t\n",
		{ 0x3E, 0x01,
		  0x06, 0x02 }
	);
}

TEST_F(AssemblerTest, label_program)
{
	ProgramAssembleTest(
		"label1:\n"
		"label2: ld a, 1\n"
		"label3: ld b, 2\n",
		{ 0x3E, 0x01,
		  0x06, 0x02 }
	);
}

TEST_F(AssemblerTest, djnz_label_program)
{
	ProgramAssembleTest(
		"ld a, 4\n"
		"ld b, 5\n"
		"loop:\n"
		"add a, b\n"
		"dec b\n"
		"djnz loop\n",
		{ 0x3E, 0x04,
		  0x06, 0x05,
		  0x80,
		  0x05,
		  0x10, 0xFC }
	);
}

TEST_F(AssemblerTest, djnz_e_program)
{
	ProgramAssembleTest(
		"ld a, 4\n"
		"ld b, 5\n"
		"loop:\n"
		"add a, b\n"
		"dec b\n"
		"djnz -2\n",
		{ 0x3E, 0x04,
		  0x06, 0x05,
		  0x80,
		  0x05,
		  0x10, 0xFC }
	);
}

TEST_F(AssemblerTest, jr_label_program)
{
	ProgramAssembleTest(
		"jr next\n"
		"ld a, 4\n"
		"ld b, 5\n"
		"next:\n",
		{ 0x18, 0x04,
		  0x3E, 0x04,
		  0x06, 0x05 }
	);
}

TEST_F(AssemblerTest, jr_e_program)
{
	ProgramAssembleTest(
		"jr 6\n"
		"ld a, 4\n"
		"ld b, 5\n"
		"next:\n",
		{ 0x18, 0x04,
		  0x3E, 0x04,
		  0x06, 0x05 }
	);
}

TEST_F(AssemblerTest, jr_c_label_program)
{
	ProgramAssembleTest(
		"jr nz, next\n"
		"jr z, next\n"
		"jr nc, next\n"
		"jr c, next\n"
		"next:\n",
		{ 0x20, 0x06,
		  0x28, 0x04,
		  0x30, 0x02,
		  0x38, 0x00 }
	);
}

TEST_F(AssemblerTest, jr_c_e_program)
{
	ProgramAssembleTest(
		"jr nz, 8\n"
		"jr z, 6\n"
		"jr nc, 4\n"
		"jr c, 2\n"
		"next:\n",
		{ 0x20, 0x06,
		  0x28, 0x04,
		  0x30, 0x02,
		  0x38, 0x00 }
	);
}

TEST_F(AssemblerTest, jp_label_program)
{
	ProgramAssembleTest(
		"jp next\n"
		"ld a, 4\n"
		"ld b, 5\n"
		"next:\n",
		{ 0xC3, 0x07, 0x00,
		  0x3E, 0x04,
		  0x06, 0x05 }
	);
}

TEST_F(AssemblerTest, jp_nn_program)
{
	ProgramAssembleTest(
		"jp 0007h\n"
		"ld a, 4\n"
		"ld b, 5\n"
		"next:\n",
		{ 0xC3, 0x07, 0x00,
		  0x3E, 0x04,
		  0x06, 0x05 }
	);
}

TEST_F(AssemblerTest, jp_cc_label_program)
{
	ProgramAssembleTest(
		"jp nz, next\n"
		"jp z, next\n"
		"jp nc, next\n"
		"jp c, next\n"
		"jp po, next\n"
		"jp pe, next\n"
		"jp p, next\n"
		"jp m, next\n"
		"next:\n",
		{ 0xC2, 0x18, 0x00,
		  0xCA, 0x18, 0x00,
		  0xD2, 0x18, 0x00,
		  0xDA, 0x18, 0x00,
		  0xE2, 0x18, 0x00,
		  0xEA, 0x18, 0x00,
		  0xF2, 0x18, 0x00,
		  0xFA, 0x18, 0x00 }
	);
}

TEST_F(AssemblerTest, jp_cc_nn_program)
{
	ProgramAssembleTest(
		"jp nz, 0018h\n"
		"jp z, 0018h\n"
		"jp nc, 0018h\n"
		"jp c, 0018h\n"
		"jp po, 0018h\n"
		"jp pe, 0018h\n"
		"jp p, 0018h\n"
		"jp m, 0018h\n"
		"next:\n",
		{ 0xC2, 0x18, 0x00,
		  0xCA, 0x18, 0x00,
		  0xD2, 0x18, 0x00,
		  0xDA, 0x18, 0x00,
		  0xE2, 0x18, 0x00,
		  0xEA, 0x18, 0x00,
		  0xF2, 0x18, 0x00,
		  0xFA, 0x18, 0x00 }
	);
}

TEST_F(AssemblerTest, call_label_program)
{
	ProgramAssembleTest(
		"call next\n"
		"ld a, 4\n"
		"ld b, 5\n"
		"next:\n",
		{ 0xCD, 0x07, 0x00,
		  0x3E, 0x04,
		  0x06, 0x05 }
	);
}

TEST_F(AssemblerTest, call_nn_program)
{
	ProgramAssembleTest(
		"call 0007h\n"
		"ld a, 4\n"
		"ld b, 5\n"
		"next:\n",
		{ 0xCD, 0x07, 0x00,
		  0x3E, 0x04,
		  0x06, 0x05 }
	);
}

TEST_F(AssemblerTest, call_cc_label_program)
{
	ProgramAssembleTest(
		"call nz, next\n"
		"call z, next\n"
		"call nc, next\n"
		"call c, next\n"
		"call po, next\n"
		"call pe, next\n"
		"call p, next\n"
		"call m, next\n"
		"next:\n",
		{ 0xC4, 0x18, 0x00,
		  0xCC, 0x18, 0x00,
		  0xD4, 0x18, 0x00,
		  0xDC, 0x18, 0x00,
		  0xE4, 0x18, 0x00,
		  0xEC, 0x18, 0x00,
		  0xF4, 0x18, 0x00,
		  0xFC, 0x18, 0x00 }
	);
}

TEST_F(AssemblerTest, call_cc_nn_program)
{
	ProgramAssembleTest(
		"call nz, 0018h\n"
		"call z, 0018h\n"
		"call nc, 0018h\n"
		"call c, 0018h\n"
		"call po, 0018h\n"
		"call pe, 0018h\n"
		"call p, 0018h\n"
		"call m, 0018h\n"
		"next:\n",
		{ 0xC4, 0x18, 0x00,
		  0xCC, 0x18, 0x00,
		  0xD4, 0x18, 0x00,
		  0xDC, 0x18, 0x00,
		  0xE4, 0x18, 0x00,
		  0xEC, 0x18, 0x00,
		  0xF4, 0x18, 0x00,
		  0xFC, 0x18, 0x00 }
	);
}

TEST_F(AssemblerTest, ld_label_program)
{
	// ld instructions that could potentially take a label
	// ld hl, (nn) 0x2A nnnnnnnn nnnnnnnn
	// ld (nn), hl 0x22 nnnnnnnn nnnnnnnn
	// ld a, (nn)  0x3A nnnnnnnn nnnnnnnn
	// ld (nn), a  0x32 nnnnnnnn nnnnnnnn
	// ld ii, (nn) 0xDD/0xFD 0x2A nnnnnnnn nnnnnnnn
	// ld ii, nn 0xDD/0xFD 0x21 nnnnnnnn nnnnnnnn
	// ld (nn), ii 0xDD/0xFD 0x22 nnnnnnnn nnnnnnnn
	// ld ss, (nn) 0xED 01ss1011 nnnnnnnn nnnnnnnn
	// ld ss, nn 0b 00ss0001 nnnnnnnn nnnnnnnn
	// ld (nn), ss 0xED 01ss1011 nnnnnnnn nnnnnnnn
	ProgramAssembleTest(
		"ld hl, (label)\n"
		"ld (label), hl\n"
		"ld a, (label)\n"
		"ld (label), a\n"
		"ld (label), ix\n"
		"ld (label), iy\n"
		"ld ix, (label)\n"
		"ld iy, (label)\n"
		"ld ix, label\n"
		"ld iy, label\n"
		"ld bc, label\n"
		"ld de, label\n"
		"ld hl, label\n"
		"ld sp, label\n"
		"ld (label), bc\n"
		"ld (label), de\n"
		"ld (label), sp\n"
		"ld bc, (label)\n"
		"ld de, (label)\n"
		"ld sp, (label)\n"
		"label:\n",
		{ 0x2A, 0x48, 0x00,
		  0x22, 0x48, 0x00, 
		  0x3A, 0x48, 0x00, 
		  0x32, 0x48, 0x00, 
		  0xDD, 0x22, 0x48, 0x00, 
		  0xFD, 0x22, 0x48, 0x00, 
		  0xDD, 0x2A, 0x48, 0x00, 
		  0xFD, 0x2A, 0x48, 0x00, 
		  0xDD, 0x21, 0x48, 0x00, 
		  0xFD, 0x21, 0x48, 0x00, 
		  0x01, 0x48, 0x00, 
		  0x11, 0x48, 0x00, 
		  0x21, 0x48, 0x00, 
		  0x31, 0x48, 0x00, 
		  0xED, 0x43, 0x48, 0x00, 
		  0xED, 0x53, 0x48, 0x00, 
		  0xED, 0x73, 0x48, 0x00, 
		  0xED, 0x4B, 0x48, 0x00, 
		  0xED, 0x5B, 0x48, 0x00, 
		  0xED, 0x7B, 0x48, 0x00 }
	);
}

TEST_F(AssemblerTest, ld_nn_program)
{
	// ld instructions that could potentially take a label
	// ld hl, (nn) 0x2A nnnnnnnn nnnnnnnn
	// ld (nn), hl 0x22 nnnnnnnn nnnnnnnn
	// ld a, (nn)  0x3A nnnnnnnn nnnnnnnn
	// ld (nn), a  0x32 nnnnnnnn nnnnnnnn
	// ld ii, (nn) 0xDD/0xFD 0x2A nnnnnnnn nnnnnnnn
	// ld ii, nn 0xDD/0xFD 0x21 nnnnnnnn nnnnnnnn
	// ld (nn), ii 0xDD/0xFD 0x22 nnnnnnnn nnnnnnnn
	// ld ss, (nn) 0xED 01ss1011 nnnnnnnn nnnnnnnn
	// ld ss, nn 0b 00ss0001 nnnnnnnn nnnnnnnn
	// ld (nn), ss 0xED 01ss1011 nnnnnnnn nnnnnnnn
	ProgramAssembleTest(
		"ld hl, (AA48h)\n"
		"ld (AA48h), hl\n"
		"ld a, (AA48h)\n"
		"ld (AA48h), a\n"
		"ld (AA48h), ix\n"
		"ld (AA48h), iy\n"
		"ld ix, (AA48h)\n"
		"ld iy, (AA48h)\n"
		"ld ix, AA48h\n"
		"ld iy, AA48h\n"
		"ld bc, AA48h\n"
		"ld de, AA48h\n"
		"ld hl, AA48h\n"
		"ld sp, AA48h\n"
		"ld (AA48h), bc\n"
		"ld (AA48h), de\n"
		"ld (AA48h), sp\n"
		"ld bc, (AA48h)\n"
		"ld de, (AA48h)\n"
		"ld sp, (AA48h)\n",
		{ 0x2A, 0x48, 0xAA,
		  0x22, 0x48, 0xAA, 
		  0x3A, 0x48, 0xAA, 
		  0x32, 0x48, 0xAA, 
		  0xDD, 0x22, 0x48, 0xAA, 
		  0xFD, 0x22, 0x48, 0xAA, 
		  0xDD, 0x2A, 0x48, 0xAA, 
		  0xFD, 0x2A, 0x48, 0xAA, 
		  0xDD, 0x21, 0x48, 0xAA, 
		  0xFD, 0x21, 0x48, 0xAA, 
		  0x01, 0x48, 0xAA, 
		  0x11, 0x48, 0xAA, 
		  0x21, 0x48, 0xAA, 
		  0x31, 0x48, 0xAA, 
		  0xED, 0x43, 0x48, 0xAA, 
		  0xED, 0x53, 0x48, 0xAA, 
		  0xED, 0x73, 0x48, 0xAA, 
		  0xED, 0x4B, 0x48, 0xAA, 
		  0xED, 0x5B, 0x48, 0xAA, 
		  0xED, 0x7B, 0x48, 0xAA }
	);
}
