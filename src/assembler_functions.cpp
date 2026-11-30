#include "assembler_functions.h"
#include "assembler.h"
#include <cassert>
#include <format>
#include <stdexcept>
#include <string_view>
#include <unordered_map>
#include <vector>

/**
 * Take the register name and map it to its corresponding ID for opcodes, given the map.
 *
 * @param reg_to_id  The mapping of register string to ID.
 * @param reg        The name of the register.
 * @return           The ID corresponding to the register name.
 */
uint8_t map_reg_to_id(std::unordered_map<std::string_view, uint8_t> reg_to_id, std::string_view reg)
{
	auto reg_id_iterator = reg_to_id.find(reg);
	if (reg_id_iterator != reg_to_id.end())
	{
		return reg_id_iterator->second;
	}
	else
	{
		return 0xFF;
	}
}

// 8-bit register to id used for opcode
std::unordered_map<std::string_view, uint8_t> REG8_TO_ID =
{
	{"b", 0},
	{"c", 1},
	{"d", 2},
	{"e", 3},
	{"h", 4},
	{"l", 5},
	{"(hl)", 6},
	{"a", 7}
};

/**
 * Take the 8-bit register name and map it to its corresponding ID for opcodes.
 *
 * @param reg8  The 8-bit register name.
 * @return      The ID corresponding to the register name.
 */
uint8_t reg8_to_id(std::string_view reg8)
{
	return map_reg_to_id(REG8_TO_ID, reg8);
}

// 16-bit register to id used for opcode, group SS (used for almost everything)
std::unordered_map<std::string_view, uint8_t> REG16_TO_ID = {
	{"bc", 0},
	{"de", 1},
	{"hl", 2},
	{"sp", 3},
};

/**
 * Take the 16-bit register name and map it to its corresponding ID for opcodes.
 *
 * @param reg16  The 16-bit register name.
 * @return       The ID corresponding to the register name.
 */
uint8_t reg16_to_id(std::string_view reg16)
{
	return map_reg_to_id(REG16_TO_ID, reg16);
}

/**
 * Take an instruction and return a list of the instruction's operands.
 * ld ix, 5000h => {"ix", "5000h"}
 * inc a => {"a"}
 * ret => {}
 *
 * @param instruction      The string representing the full instruction with operands.
 * @param end_of_mnemonic  The index of the start of the first operand, or the end of the string if there are no operands.
 * @return                 A vector of strings representing the operands of the instruction.
 */
std::vector<std::string_view> get_operands(std::string_view instruction, size_t end_of_mnemonic)
{
	if (end_of_mnemonic == instruction.npos)
	{
		return {};
	}

	size_t comma_location = instruction.find(", ", end_of_mnemonic);

	if (comma_location == instruction.npos)
	{
		/*
		 * inc a
		 *    ^
		 *    e
		 *    o
		 *    m
		 */
		return { instruction.substr(end_of_mnemonic + 1) };
	}
	else
	{
		/*
		 * ld a, b
		 *   ^ ^
		 *   e c
		 *   o l
		 *   m
		 */
		assert(comma_location != instruction.npos);
		size_t first_operand_length = comma_location - end_of_mnemonic - 1;
		return {
			instruction.substr(end_of_mnemonic + 1, first_operand_length),
			instruction.substr(comma_location + 2)
		};
	}
}

/**
 * Throws an error if the number of operands is not the given number. Used to ensure improper instructions are not encoded into anything.
 *
 * @param operands  The operands.
 * @param length    The expected number of operands.
 */
void assert_operands_is_length(std::vector<std::string_view>& operands, size_t length)
{
	size_t operands_length = operands.size();
	if (operands_length != length)
	{
		throw std::invalid_argument(std::format("expected {} operands, got {}", length, operands_length));
	}
}

/**
 * Throws an error if the number of operands is not between the given numbers, including the numbers. Used to ensure improper instructions are not encoded into anything.
 *
 * @param operands  The operands.
 * @param low       The lower bound for number of operands (inclusive).
 * @param high      The upper bound for number of operands (inclusive).
 */
void assert_operands_is_between_length(std::vector<std::string_view>& operands, size_t low, size_t high)
{
	size_t operands_length = operands.size();
	if (operands_length < low || operands_length > high)
	{
		throw std::invalid_argument(std::format("expected {}-{} operands, got {}", low, high, operands_length));
	}
}

/**
 * Encode a string representing a number into a number. Supports binary, octal, decimal, hexadecimal.
 * 1010000b = %1010000 = 120o = o120 = 80 = 50h = $50
 *
 * @param number_string  The string representing the number.
 * @return               32-bit integer that is the number. Throws an error if it can't convert the number.
 */
int encode_number(std::string_view number_string)
{
	int base {};
	int sign { 1 };
	std::string_view number_part { number_string };
	char start_char = number_string.front();
	char end_char = number_string.back();
	// handle sign
	if (start_char == '-')
	{
		sign = -1;
		number_part.remove_prefix(1);
		start_char = number_string.front();
	}
	else if (start_char == '+')
	{
		number_part.remove_prefix(1);
		start_char = number_string.front();
	}

	// handle base
	if (start_char == '%')
	{
		base = 2;
		number_part.remove_prefix(1);
	}
	else if (end_char == 'b')
	{
		base = 2;
		number_part.remove_suffix(1);
	}
	else if (start_char == 'o')
	{
		base = 8;
		number_part.remove_prefix(1);
	}
	else if (end_char == 'o')
	{
		base = 8;
		number_part.remove_suffix(1);
	}
	else if (start_char == '$')
	{
		base = 16;
		number_part.remove_prefix(1);
	}
	else if (end_char == 'h')
	{
		base = 16;
		number_part.remove_suffix(1);
	}
	else
	{
		base = 10;
		// no characters to remove
	}

	return sign * std::stoi(std::string(number_part), nullptr, base);
}

/**
 * Encode a string representing a number into a signed 8-bit number. Support binary, octal, hexadecimal, or decimal.
 * 1010000b = %1010000 = 120o = o120 = 80 = 50h = $50
 *
 * @param offset_number8  The string containing the number to encode.
 * @return                The 8-bit number represented. Throw an exception if the number doesn't fit inside 8 bits.
 */
uint8_t encode_number_offset8(std::string_view offset_number8)
{
	int encoded_number = encode_number(offset_number8);
	if (encoded_number < INT8_MIN || encoded_number > INT8_MAX)
	{
		throw std::out_of_range(
			std::format("{} is outside the bounds of -128 to 127", offset_number8)
		);
	}
	else
	{
		union {
			int i;
			unsigned u;
		} x = { encoded_number };
		return static_cast<uint8_t>(x.u);
	}
}

/**
 * Encode a string representing a number into an unsigned 8-bit number. Support binary, octal, hexadecimal, or decimal.
 * 1010000b = %1010000 = 120o = o120 = 80 = 50h = $50
 *
 * @param number8  The string containing the number to encode.
 * @return         The 8-bit number represented. Raise an exception if the number doesn't fit inside 8 bits.
 */
uint8_t encode_number8(std::string_view number8)
{
	int encoded_number = encode_number(number8);
	if (encoded_number < 0 || encoded_number > UINT8_MAX)
	{
		throw std::out_of_range(
			std::format("{} is outside the bounds of 0 to 255", number8)
		);
	}
	else
	{
		return static_cast<uint8_t>(encoded_number);
	}
}

/**
 * Encode a string representing a number into an unsigned 16-bit number. Support binary, octal, hexadecimal, or decimal.
 *
 * @param number16  The string containing the number to encode.
 * @return          The 16-bit number represented. Raise an exception if the number doesn't fit inside 16 bits.
 */
std::pair<uint8_t, uint8_t> encode_number16(std::string_view number16)
{
	int encoded_number = encode_number(number16);
	if (encoded_number < 0 || encoded_number > UINT16_MAX)
	{
		throw std::out_of_range(
			std::format("{} is outside the bounds of 0 to 65535", number16)
		);
	}
	else
	{
		return std::pair(encoded_number & 0xFF, encoded_number >> 8);
	}
}

/**
 * Append the bytes representing the given string of a 16-bit integer to the bytes object.
 * {0x7F}, "1234h" => {0x7F, 0x34, 0x12}
 *
 * @param bytes     The bytes object to append to.
 * @param number16  The string representing the 16-bit integer.
 */
void push_back16(bytes_t& bytes, std::string_view number16)
{
	auto [lo, hi] = encode_number16(number16);
	bytes.push_back(lo);
	bytes.push_back(hi);

}

/**
 * Append the bytes representing the given string of a 16-bit indirect address to the bytes object.
 * {0x7F}, "(1234h)" => {0x7F, 0x34, 0x12}
 *
 * @param bytes     The bytes object to append to.
 * @param number16  The string representing the 16-bit indirect address.
 */
void push_back16_indirect(bytes_t& bytes, std::string_view number_string16)
{
	number_string16.remove_prefix(1);
	number_string16.remove_suffix(1);
	push_back16(bytes, number_string16);
}

/**
 * Append the bytes representing the offset given as an indexed address from IX or IY to the bytes object.
 * {0x7F}, "(iy+2)" => {0x7F, 0x02}
 *
 * @param bytes             The bytes object to append to.
 * @param index_reg_string  The string representing the indexed address from IX or IY. If no offset is given, append 0x00.
 */
void push_back8_offset(bytes_t& bytes, std::string_view index_reg_string)
{
	if (index_reg_string[3] == ')')
	{
		// (ii)
		bytes.push_back(0x00);
	}
	else
	{
		// (ii+d)
		//    ^
		//    start of offset
		bytes.push_back(encode_number_offset8(index_reg_string.substr(3)));
	}
}

/**
 * Take the character 'x' or 'y' corresponding to IX or IY, and return the prefix byte for the appropriate register.
 * 'x' => 0xDD
 * 'y' => 0xFD
 *
 * @param index_reg  The character 'x' or 'y'.
 * @return           0xDD or 0xFD. Throws an error if the character is not 'x' or 'y'.
 */
uint8_t get_index_reg_byte(char index_reg)
{
	switch (index_reg)
	{
		case 'x':
			return 0xDD;
		case 'y':
			return 0xFD;
		default:
			throw std::invalid_argument(std::format("unknown index register i{}", index_reg));
	}
}

/**
 * Append the byte representing IX (0xDD) or IY (0xFD) to the bytes object given the index register name.
 * {}, "ix" => {0xDD}
 * {}, "iy" => {0xFD}
 *
 * @param bytes             The bytes object to append to.
 * @param index_reg_string  Either "ix" or "iy".
 */
void push_back_index_reg_byte(bytes_t& bytes, std::string_view index_reg_string)
{
	// ii
	//  ^
	//  x/y
	bytes.push_back(get_index_reg_byte(index_reg_string[1]));
}

/**
 * Append the byte representing IX (0xDD) or IY (0xFD) to the bytes object given the indexed address.
 * {}, "(ix+2)" => {0xDD}
 * {}, "(iy-5)" => {0xFD}
 *
 * @param bytes             The bytes object to append to.
 * @param index_reg_string  The string representing the indexed address from IX or IY.
 */
void push_back_index_reg_byte_indirect(bytes_t& bytes, std::string_view index_reg_string)
{
	// (ii+d)
	//   ^
	//   x/y
	bytes.push_back(get_index_reg_byte(index_reg_string[2]));
}

// A comprehensive map of all instructions that take 0 operands to the instruction's bytes.
std::unordered_map<std::string_view, bytes_t> MNEMONIC_TO_BYTES_0_OPERANDS =
{
	{"nop", {0x00}},
	{"rlca", {0x07}},
	{"rrca", {0x0F}},
	{"rla", {0x17}},
	{"rra", {0x1F}},
	{"daa", {0x27}},
	{"cpl", {0x2F}},
	{"scf", {0x37}},
	{"ccf", {0x3F}},
	{"halt", {0x76}},
	{"ret", {0xC9}},
	{"exx", {0xD9}},
	{"di", {0xF3}},
	{"ei", {0xFB}},
	{"neg", {0xED, 0x44}},
	{"retn", {0xED, 0x45}},
	{"reti", {0xED, 0x4D}},
	{"rrd", {0xED, 0x67}},
	{"rld", {0xED, 0x6F}},
	{"ldi", {0xED, 0xA0}},
	{"cpi", {0xED, 0xA1}},
	{"ini", {0xED, 0xA2}},
	{"outi", {0xED, 0xA3}},
	{"ldd",  {0xED, 0xA8}},
	{"cpd",  {0xED, 0xA9}},
	{"ind",  {0xED, 0xAA}},
	{"outd", {0xED, 0xAB}},
	{"ldir",  {0xED, 0xB0}},
	{"cpir",  {0xED, 0xB1}},
	{"inir",  {0xED, 0xB2}},
	{"outir", {0xED, 0xB3}},
	{"lddr",  {0xED, 0xB8}},
	{"cpdr",  {0xED, 0xB9}},
	{"indr",  {0xED, 0xBA}},
	{"outdr", {0xED, 0xBB}},
};

/**
 * Map an instruction with 0 operands to its corresponding bytes.
 *
 * @param instruction  The instruction that has 0 operands.
 * @return             The bytes for that instruction. Throws an error if it is invalid.
 */
bytes_t encode_0_operand_instruction(std::string_view instruction)
{
	auto bytes_iterator = MNEMONIC_TO_BYTES_0_OPERANDS.find(instruction);
	if (bytes_iterator != MNEMONIC_TO_BYTES_0_OPERANDS.end())
	{
		return bytes_iterator->second;
	}
	else
	{
		throw std::invalid_argument(std::format("Unknown 0-operand instruction {}", instruction));
	}
}
