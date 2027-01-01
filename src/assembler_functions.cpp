#include "assembler_functions.h"
#include "assembler.h"
#include <cassert>
#include <format>
#include <stdexcept>
#include <string_view>

/**
 * Take the register name and map it to its corresponding ID for opcodes, given the map.
 *
 * @param reg_to_id  The mapping of register string to ID.
 * @param reg        The name of the register.
 * @return           The ID corresponding to the register name.
 */
byte map_string_to_id(string_to_id_map_t reg_to_id, std::string_view reg)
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
string_to_id_map_t REG8_TO_ID =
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
byte reg8_to_id(std::string_view reg8)
{
	return map_string_to_id(REG8_TO_ID, reg8);
}

// 16-bit register to id used for opcode, group SS (used for almost everything)
string_to_id_map_t REG16_TO_ID = {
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
byte reg16_to_id(std::string_view reg16)
{
	return map_string_to_id(REG16_TO_ID, reg16);
}

//
string_to_id_map_t CONDITION_TO_ID = {
	{"nz", 0},
	{"z", 1},
	{"nc", 2},
	{"c", 3},
	{"po", 4},
	{"pe", 5},
	{"p", 6},
	{"m", 7},
};

/**
 * Take the condition and map it to its corresponding ID for opcodes.
 *
 * @param condition  The condition.
 * @return           The ID corresponding to the condition.
 */
byte condition_to_id(std::string_view condition)
{
	return map_string_to_id(CONDITION_TO_ID, condition);
}

/**
 * Take an instruction and return the mnemonic + list of the instruction's operands.
 * ld ix, 5000h => {"ld", {"ix", "5000h"}}
 * inc a => {"inc", {"a"}}
 * ret => {"ret", {}}
 *
 * @param instruction      The string representing the full instruction with operands.
 * @return                 A pair of the mnemonic and the operands to the instruction.
 */
std::pair<mnemonic_t, operands_t> split_instruction(std::string_view instruction) {
	size_t end_of_mnemonic = instruction.find(' ');
	mnemonic_t mnemonic = instruction.substr(0, end_of_mnemonic);
	operands_t operands {};
	if (end_of_mnemonic != instruction.npos)
	{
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
			operands.push_back(instruction.substr(end_of_mnemonic + 1));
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
			operands.push_back(instruction.substr(end_of_mnemonic + 1, first_operand_length));
			operands.push_back(instruction.substr(comma_location + 2));
		}
	}
	return { mnemonic, operands };
}

/**
 * Throws an error if the number of operands is not the given number. Used to ensure improper instructions are not encoded into anything.
 *
 * @param operands  The operands.
 * @param length    The expected number of operands.
 */
void assert_operands_is_length(operands_t& operands, size_t length)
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
void assert_operands_is_between_length(operands_t& operands, size_t low, size_t high)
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
 * Take a 8-bit signed number and convert it into the byte representation for an 8-bit number.
 * **NO BOUNDS CHECKING IS DONE ON OFFSET, DO IT BEFORE YOU CALL THIS**
 *
 * @param offset  The 8-bit signed number to turn into a byte. Passed as a 32-bit int because of std::stoi.
 * @return        The byte representation of that 8-bit signed number.
 */
byte offset_to_byte(int offset)
{
		union {
			int i;
			unsigned u;
		} x = { offset };
		return static_cast<byte>(x.u); // byte == uint8_t
}

/**
 * Encode a string representing a number into a signed 8-bit number. Support binary, octal, hexadecimal, or decimal.
 * 1010000b = %1010000 = 120o = o120 = 80 = 50h = $50
 *
 * @param offset_number8  The string containing the number to encode.
 * @return                The 8-bit number represented. Throw an exception if the number doesn't fit inside 8 bits.
 */
byte encode_number_offset8(std::string_view offset_number8)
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
		return offset_to_byte(encoded_number);
	}
}

/**
 * Encode a string representing a relative jump offset into a signed 8-bit number. Support binary, octal, hexadecimal, or decimal.
 * 1010000b = %1010000 = 120o = o120 = 80 = 50h = $50
 *
 * @param reljumpoffset_number8	The string containing the number to encode.
 * @return						The 8-bit number minus 2 represented as a byte. Throw an exception if the number doesn't fit inside the adjusted 8 bit window.
 */
byte encode_number_reljumpoffset8(std::string_view reljumpoffset_number8)
{
	int encoded_number = encode_number(reljumpoffset_number8);
	if (encoded_number < INT8_MIN + 2 || encoded_number > INT8_MAX + 2)
	{
		throw std::out_of_range(
			std::format("{} is outside the bounds of -126 to 129", reljumpoffset_number8)
		);
	}
	else
	{
		return offset_to_byte(encoded_number - 2);
	}
}

/**
 * Encode a string representing a number into an unsigned 8-bit number. Support binary, octal, hexadecimal, or decimal.
 * 1010000b = %1010000 = 120o = o120 = 80 = 50h = $50
 *
 * @param number8  The string containing the number to encode.
 * @return         The 8-bit number represented. Raise an exception if the number doesn't fit inside 8 bits.
 */
byte encode_number8(std::string_view number8)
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
		return static_cast<byte>(encoded_number); // byte == uint8_t
	}
}

void push_back_number8(bytes_t &bytes, std::string_view number8)
{
	bytes.push_back(encode_number8(number8));
}

/**
 * Encode a string representing a number into an unsigned 16-bit number. Support binary, octal, hexadecimal, or decimal.
 *
 * @param number16  The string containing the number to encode.
 * @return          The 16-bit number represented. Raise an exception if the number doesn't fit inside 16 bits.
 */
uint16_t encode_number16(std::string_view number16)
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
		return encoded_number;
	}
}

/**
 * Append the bytes representing the given string of a 16-bit integer to the bytes object.
 * {0x7F}, "1234h" => {0x7F, 0x34, 0x12}
 *
 * @param bytes     The bytes object to append to.
 * @param number16  The string representing the 16-bit integer.
 */
void push_back_number16(bytes_t& bytes, std::string_view number16)
{
	uint16_t encoded_number = encode_number16(number16);
	byte lo = encoded_number & 0xFF;
	byte hi = encoded_number >> 8;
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
void push_back_indirect16(bytes_t& bytes, std::string_view number_string16)
{
	number_string16.remove_prefix(1);
	number_string16.remove_suffix(1);
	push_back_number16(bytes, number_string16);
}

/**
 * Append the bytes representing the offset given as an indexed address from IX or IY to the bytes object.
 * {0x7F}, "(iy+2)" => {0x7F, 0x02}
 *
 * @param bytes             The bytes object to append to.
 * @param index_reg_string  The string representing the indexed address from IX or IY. If no offset is given, append 0x00.
 */
void push_back_offset8(bytes_t& bytes, std::string_view index_reg_string)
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
 * Append the byte representing the relative jump offset given as an integer between -126 to 129 to the bytes object.
 * {0x18}, "2" => {0x18, 0x00}
 *
 * @param bytes           The bytes object to append to.
 * @param reljumpoffset8  The string representing the relative jump offset.
 */
void push_back_reljumpoffset8(bytes_t &bytes, std::string_view reljumpoffset8) 
{
	bytes.push_back(encode_number_reljumpoffset8(reljumpoffset8));
}

/**
 * Given the jump start address and end address, calculate the relative jump byte "d" for the jr/djnz instructions.
 * {0x0000, 0x0010} -> 0x08 (the jr/djnz instructions add 2 to the jump byte before executing)
 *
 * @param start_address  The 16-bit start address of the jump.
 * @param end_address    The 16-bit end address of the jump.
 * @return               The appropriate byte to insert for encoding the jr/djnz instruction.
 */
byte get_jump_offset_byte(uint16_t start_address, uint16_t end_address)
{
	int difference = end_address - start_address;
	if (difference < INT8_MIN + 2 || difference > INT8_MAX + 2)
	{
		throw std::out_of_range(
			std::format("jump distance {} is outside the bounds of -126 to 129", difference)
		);
	}
	else
	{
		return offset_to_byte(difference - 2);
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
byte get_index_reg_byte(char index_reg)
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

/**
 * Use a lookup table to map the given key to the bytes of the associated instruction. Returns an empty bytes_t object if the key is not found.
 *
 * @param lookup_table  A map that maps a string key to a bytes_t output. The key could be any part of the instruction that is relevant.
 * @param key           The key to attempt the lookup on.
 * @return              Either the corresponding bytes of the instruction associated with the key or an empty bytes_t if it wasn't found.
 */
bytes_t encode_from_lookup(string_to_bytes_map_t lookup_table, std::string_view key)
{
	auto bytes_iterator = lookup_table.find(key);
	if (bytes_iterator != lookup_table.end())
	{
		return bytes_iterator->second;
	}
	else
	{
		return {};
	}
}

/**
 * Encode an instruction that takes a single 8-bit register operand or (ii+d) operand.
 * {0x20}, "b" => {0x21}
 * {0x20}, "(ix+1)" => {0xDD, 0x26, 0x01}
 *
 * @param opcode_bytes  The base opcode of the instruction without the 8-bit register encoded.
 * @param reg8          Either an 8-bit register, (hl), or (ii+d) type operand.
 * @return              The encoded instruction given the operand. Throws an error if the given operand is invalid.
 */
bytes_t encode_1_reg8_operand_instruction(bytes_t& opcode_bytes, std::string_view reg8)
{
	if (byte reg8_id = reg8_to_id(reg8); reg8_id != 0xFF)
	{
		opcode_bytes.back() |= reg8_id;
		return opcode_bytes;
	}
	else if (reg8.starts_with("(i"))
	{
		bytes_t bytes = {};
		push_back_index_reg_byte_indirect(bytes, reg8);
		bytes.append_range(opcode_bytes);
		bytes.back() |= 0b110; // (ii+d) instructions use the id of (hl), which is 110
		push_back_offset8(bytes, reg8);
		return bytes;
	}
	else
	{
		throw std::invalid_argument(std::format("Invalid register {} for 1-reg8-operand instruction", reg8));
	}
}

/**
 * Encode an instruction that takes a condition.
 * {0x20}, "nz" => {0x21}
 * {0x20}, "z" => {0x22}
 *
 * @param opcode     The base opcode without the condition encoded
 * @param condition  One of the 8 valid jump conditions.
 * @return           The encoded instruction given the condition. Throws an error if the given condition is invalid.
 */
byte encode_condition_operand_instruction(byte opcode, std::string_view condition)
{
	if (byte condition_id = condition_to_id(condition); condition_id != 0xFF)
	{
		opcode |= (condition_id << 3);
		return opcode;
	}
	else
	{
		throw std::invalid_argument(std::format("Invalid condition {} for condition instruction", condition));
	}
}

/**
 * Encode a bit manipulation instruction (set, res, bit) given the two operands it takes.
 * {0xCB, 0x40}, "1", "b" => {0xCB, 0x48}
 * {0xCB, 0x40}, "1", "(ix+1)" => {0xDD, 0xCB, 0x4E, 0x01}
 *
 * @param opcode_bytes  The base opcode without either operand encoded.
 * @param operand1      Which bit to operate on for the instruction.
 * @param operand2      The 8-bit register, (hl), or (ii+d) to operate on.
 * @return              The encoded instruction given both operands. Throws an error if either operand is invalid.
 */
bytes_t encode_bit_manip_instruction(bytes_t& opcode_bytes, std::string_view operand1, std::string_view operand2)
{
	byte bit_number = encode_number8(operand1);
	if (bit_number > 7)
	{
		assert(bit_number >= 0); // we are guaranteed this from encode_number8
		throw std::out_of_range(std::format("First operand to bit manip instruction doesn't fall within range 0 <= {} <= 7", bit_number));
	}
	if (byte reg8_id = reg8_to_id(operand2); reg8_id != 0xFF)
	{
		opcode_bytes.back() |= (bit_number << 3 | reg8_id);
		return opcode_bytes;
	}
	else if (operand2.starts_with("(i"))
	{
		bytes_t bytes = {};
		push_back_index_reg_byte_indirect(bytes, operand2);
		bytes.append_range(opcode_bytes);
		bytes.back() |= (bit_number << 3 | 0b110); // (ii+d) instructions use the id of (hl), which is 110
		push_back_offset8(bytes, operand2);
		return bytes;
	}
	else
	{
		throw std::invalid_argument(std::format("Invalid second operand {} for bit manip instruction", operand2));
	}
}
