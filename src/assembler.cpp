#include "assembler.h"
#include "assembler_functions.h"
#include <cassert>
#include <format>
#include <stdexcept>
#include <string>
#include <unordered_map>

enum class label_gap_size
{
	byte,
	word,
};

struct label_gap
{
	uint16_t address;
	label_gap_size size;
	std::string label;
};

enum class number_operand_t
{
	none,
	offset8,
	direct16,
	indirect16,
};

struct partial_decode
{
	bytes_t instruction_bytes;
	number_operand_t operand_type;
	std::string_view operand;
};

Assembler::Assembler(Memory *memory)
{
	mem_ptr = 0;
	this->memory = memory;
}

// A comprehensive map of all instructions that take 0 operands to the instruction's bytes.
string_to_bytes_map_t MNEMONIC_TO_BYTES_0_OPERANDS =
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

// Map special case ld a, XX instructions to their corresponding bytes based on the second operand.
string_to_bytes_map_t LD_A_X_TO_BYTES =
{
	{"(bc)", {0x0A}},
	{"(de)", {0x1A}},
	{"(hl)", {0x7E}},
	{"i", {0xED, 0x57}},
	{"r", {0xED, 0x5F}},
};

// Map special case ld XX, a instructions to their corresponding bytes based on the first operand.
string_to_bytes_map_t LD_X_A_TO_BYTES =
{
	{"(bc)", {0x02}},
	{"(de)", {0x12}},
	{"(hl)", {0x77}},
	{"i", {0xED, 0x47}},
	{"r", {0xED, 0x4F}},
};

// Map XX r instructions to their base opcode before bitwise-or with the 8-bit register id.
string_to_bytes_map_t MNEMONIC_TO_BASE_OPCODE_1_REG8_OPERAND =
{
	{"sub", {0x90}},
	{"and", {0xA0}},
	{"xor", {0xA8}},
	{"or", {0xB0}},
	{"cp", {0xB8}},
	{"rlc", {0xCB, 0x00}},
	{"rrc", {0xCB, 0x08}},
	{"rl", {0xCB, 0x10}},
	{"rr", {0xCB, 0x18}},
	{"sla", {0xCB, 0x20}},
	{"sra", {0xCB, 0x28}},
	{"srl", {0xCB, 0x38}},
};

// Map the arithmetic XX a, r instructions to their base opcode before bitwise-or with the 8-bit register id.
string_to_bytes_map_t MNEMONIC_TO_BASE_OPCODE_EFFECTIVE_1_REG8_OPERAND =
{
	{"add", {0x80}},
	{"adc", {0x88}},
	{"sbc", {0x98}},
};

string_to_bytes_map_t MNEMONIC_TO_BASE_OPCODE_BIT_MANIP =
{
	{"bit", {0xCB, 0x40}},
	{"res", {0xCB, 0x80}},
	{"set", {0xCB, 0xC0}},
};

/**
 * Encode a single instruction to its corresponding bytes.
 *
 * @param instruction  A string containing any single instruction.
 * @return             A list of bytes representing that instruction.
 */
bytes_t encode_no_label(mnemonic_t mnemonic, operands_t operands)
{
	bytes_t bytes = {};
	size_t num_operands = operands.size();
	if (num_operands == 0)
	{
		bytes = encode_from_lookup(MNEMONIC_TO_BYTES_0_OPERANDS, mnemonic);
		if (bytes.empty())
		{
			throw std::invalid_argument(std::format("Unknown 0-operand instruction {}", mnemonic));
		}
		else
		{
			return bytes;
		}
	}
	else if (num_operands == 1)
	{
		std::string_view operand = operands[0];
		bytes_t opcode_bytes = encode_from_lookup(MNEMONIC_TO_BASE_OPCODE_1_REG8_OPERAND, mnemonic);
		if (!opcode_bytes.empty())
		{
			return encode_1_reg8_operand_instruction(opcode_bytes, operand);
		}
	}
	else
	{
		assert(num_operands == 2);
		std::string_view operand1 = operands[0];
		std::string_view operand2 = operands[1];
		bytes_t opcode_bytes = encode_from_lookup(MNEMONIC_TO_BASE_OPCODE_EFFECTIVE_1_REG8_OPERAND, mnemonic);
		if (!opcode_bytes.empty())
		{
			if (operand1 != "a")
			{
				throw std::invalid_argument(std::format("instruction {} must have first operand a, instead had {}", mnemonic, operand1));
			}
			return encode_1_reg8_operand_instruction(opcode_bytes, operand2);
		}
		opcode_bytes = encode_from_lookup(MNEMONIC_TO_BASE_OPCODE_BIT_MANIP, mnemonic);
		if (!opcode_bytes.empty())
		{
			return encode_bit_manip_instruction(opcode_bytes, operand1, operand2);
		}

	}

	if (mnemonic == "ld")
	{
		assert_operands_is_length(operands, 2);
		std::string_view operand1 = operands[0];
		std::string_view operand2 = operands[1];

		if (operand1.starts_with("(i"))
		{
			push_back_index_reg_byte_indirect(bytes, operand1);
			if (byte reg8_id = reg8_to_id(operand2); reg8_id != 0xFF)
			{
				// ld (ii+d), r 0xDD/0xFD 01110rrr dddddddd
				bytes.push_back(0b01110000 | reg8_id);
				push_back_offset8(bytes, operand1);
				return bytes;
			}
			else
			{
				// ld (ii+d), n 0xDD/0xFD 0x36 dddddddd nnnnnnnn
				bytes.push_back(0x36);
				push_back_offset8(bytes, operand1);
				push_back_number8(bytes, operand2);
				return bytes;
			}
		}
		else if (operand2.starts_with("(i"))
		{
			push_back_index_reg_byte_indirect(bytes, operand2);
			if (byte reg8_id = reg8_to_id(operand1); reg8_id != 0xFF)
			{
				// ld r, (ii+d) 0xDD/0xFD 01rrr110 dddddddd
				bytes.push_back(0b01000110 | reg8_id << 3);
				push_back_offset8(bytes, operand2);
				return bytes;
			}
			else
			{
				throw std::invalid_argument(
					std::format("Unknown instruction ld {}, {} (expected ld r, (ii+d))", operand1, operand2)
				);
			}
		}

		if (operand1 == "hl")
		{
			if (operand2.front() == '(')
			{
				// ld hl, (nn) 0x2A nnnnnnnn nnnnnnnn
				bytes.push_back(0x2A);
				push_back_indirect16(bytes, operand2);
				return bytes;
			}
		}
		else if (operand2 == "hl")
		{
			if (operand1 == "sp")
			{
				// ld sp, hl  0xF9
				bytes.push_back(0xF9);
				return bytes;
			}
			else if (operand1.front() == '(')
			{
				// ld (nn), hl 0x22 nnnnnnnn nnnnnnnn
				bytes.push_back(0x22);
				push_back_indirect16(bytes, operand1);
				return bytes;
			}
		}
		//deal with special "a" ld's
		else if (operand1 == "a")
		{
			// ld a, (bc)  0x0A
			// ld a, (de)  0x1A
			// ld a, (hl)  0x7E ; This is covered by later cases, but cover it here so we can do 0x3A
			// ld a, i 0xED 0x57
			// ld a, r 0xED 0x5F
			bytes = encode_from_lookup(LD_A_X_TO_BYTES, operand2);
			if (!bytes.empty())
			{
				return bytes;
			}
			else if (operand2.front() == '(')
			{
				// ld a, (nn)  0x3A nnnnnnnn nnnnnnnn
				bytes.push_back(0x3A);
				push_back_indirect16(bytes, operand2);
				return bytes;
			}
		}
		else if (operand2 == "a")
		{
			// ld (bc), a  0x02
			// ld (de), a  0x12
			// ld (hl), a  0x77 ; This is covered by later cases, but cover it here so we can do 0x32
			// ld i, a 0xED 0x47
			// ld r, a 0xED 0x4F
			bytes = encode_from_lookup(LD_X_A_TO_BYTES, operand1);
			if (!bytes.empty())
			{
				return bytes;
			}
			else if (operand1.front() == '(')
			{
				// ld (nn), a  0x32 nnnnnnnn nnnnnnnn
				bytes.push_back(0x32);
				push_back_indirect16(bytes, operand1);
				return bytes;
			}
		}

		// ix/iy checking must be done after doing ld a, i instructions
		if (operand1.front() == 'i')
		{
			push_back_index_reg_byte(bytes, operand1);
			if (operand2.front() == '(')
			{
				// ld ii, (nn) 0xDD/0xFD 0x2A nnnnnnnn nnnnnnnn
				bytes.push_back(0x2A);
				push_back_indirect16(bytes, operand2);
				return bytes;
			}
			else
			{
				// ld ii, nn 0xDD/0xFD 0x21 nnnnnnnn nnnnnnnn
				bytes.push_back(0x21);
				push_back_number16(bytes, operand2);
				return bytes;
			}
		}
		else if (operand2.front() == 'i')
		{
			push_back_index_reg_byte(bytes, operand2);
			if (operand1 == "sp")
			{
				// ld sp, ii 0xDD/0xFD 0xF9
				bytes.push_back(0xF9);
				return bytes;
			}
			else
			{
				// ld (nn), ii 0xDD/0xFD 0x22 nnnnnnnn nnnnnnnn
				bytes.push_back(0x22);
				push_back_indirect16(bytes, operand1);
				return bytes;
			}

		}

		byte op1_reg8_id = reg8_to_id(operand1);
		byte op2_reg8_id = reg8_to_id(operand2);
		if (op1_reg8_id != 0xFF)
		{
			if (op2_reg8_id != 0xFF)
			{
				// ld r, r' 0b 01rrrRRR
				bytes.push_back(0b01000000 | (op1_reg8_id << 3) | op2_reg8_id);
				return bytes;
			}
			else
			{
				// ld r, n 0b 00rrr110 nnnnnnnn
				bytes.push_back(0b00000110 | (op1_reg8_id << 3));
				push_back_number8(bytes, operand2);
				return bytes;
			}
		}

		if (byte op1_reg16_id = reg16_to_id(operand1); op1_reg16_id != 0xFF)
		{
			if (operand2.front() == '(')
			{
				// ld ss, (nn) 0xED 01ss1011 nnnnnnnn nnnnnnnn
				bytes.push_back(0xED);
				bytes.push_back(0b01001011 | op1_reg16_id << 4);
				push_back_indirect16(bytes, operand2);
				return bytes;
			}
			else
			{
				// ld ss, nn 0b 00ss0001 nnnnnnnn nnnnnnnn
				bytes.push_back(0b00000001 | op1_reg16_id << 4);
				push_back_number16(bytes, operand2);
				return bytes;
			}

		}
		else if (byte op2_reg16_id = reg16_to_id(operand2); op2_reg16_id != 0xFF)
		{
			if (operand1.front() == '(')
			{
				// ld (nn), ss 0xED 01ss1011 nnnnnnnn nnnnnnnn
				bytes.push_back(0xED);
				bytes.push_back(0b01000011 | op2_reg16_id << 4);
				push_back_indirect16(bytes, operand1);
				return bytes;
			}
			else
			{
				throw std::invalid_argument(
					std::format("Unknown instruction ld {}, {} (expected ld (nn), ss)", operand1, operand2)
				);
			}
		}
	}
	else if (mnemonic == "inc")
	{
		assert_operands_is_length(operands, 1);
		std::string_view operand = operands[0];
		if (operand.front() == 'i')
		{
			// inc ii 0xDD/0xFD 0x23
			push_back_index_reg_byte(bytes, operand);
			bytes.push_back(0x23);
			return bytes;
		}
		else if (operand.starts_with("(i"))
		{
			// inc (ii+d) 0xDD/0xFD 0x34 dddddddd
			push_back_index_reg_byte_indirect(bytes, operand);
			bytes.push_back(0x34);
			push_back_offset8(bytes, operand);
			return bytes;
		}
		else if (byte reg8_id = reg8_to_id(operand); reg8_id != 0xFF)
		{
			// inc r 00rrr100
			bytes.push_back(0b00000100 | (reg8_id << 3));
			return bytes;
		}
		else if (byte reg16_id = reg16_to_id(operand); reg16_id != 0xFF)
		{
			// inc ss 00ss0011
			bytes.push_back(0b00000011 | (reg16_id << 4));
			return bytes;
		}
		else
		{
			throw std::invalid_argument(std::format("unknown operand {} to inc", operand));
		}
	}
	else if (mnemonic == "dec")
	{
		assert_operands_is_length(operands, 1);
		std::string_view operand = operands[0];
		if (operand.front() == 'i')
		{
			// dec ii 0xDD/0xFD 0x2B
			push_back_index_reg_byte(bytes, operand);
			bytes.push_back(0x2B);
			return bytes;
		}
		else if (operand.starts_with("(i"))
		{
			// dec (ii+d) 0xDD/0xFD 0x35 dddddddd
			push_back_index_reg_byte_indirect(bytes, operand);
			bytes.push_back(0x35);
			push_back_offset8(bytes, operand);
			return bytes;
		}
		else if (byte reg8_id = reg8_to_id(operand); reg8_id != 0xFF)
		{
			// dec r 00rrr101
			bytes.push_back(0b00000101 | (reg8_id << 3));
			return bytes;
		}
		else if (byte reg16_id = reg16_to_id(operand); reg16_id != 0xFF)
		{
			// dec ss 00ss1011
			bytes.push_back(0b00001011 | (reg16_id << 4));
			return bytes;
		}
		else
		{
			throw std::invalid_argument(std::format("unknown operand {} to dec", operand));
		}
	}
	throw std::invalid_argument(std::format("unknown instruction {} {}", mnemonic, operands));
}

bytes_t Assembler::encode_instruction_no_label(std::string_view instruction)
{
	auto [mnemonic, operands] = split_instruction(instruction);
	return encode_no_label(mnemonic, operands);
}

partial_decode partial_encode_instruction_maybe_label(mnemonic_t mnemonic, operands_t operands)
{
	if (mnemonic == "jr")
	{
		assert_operands_is_between_length(operands, 1, 2);
		switch (operands.size())
		{
			case 1:
			{
				// jr d 0x18 dddddddd
				return { {0x18}, number_operand_t::offset8, operands[0] };
			}
			case 2:
			{
				// jr c, d 001cc000 dddddddd
				byte instruction_byte = encode_condition_operand_instruction(0x00, operands[0]);
				if (instruction_byte > 0x18)
				{
					throw std::invalid_argument(std::format("jr c, d cannot take condition {}", operands[0]));
				}
				instruction_byte |= 0x20;
				return { {instruction_byte}, number_operand_t::offset8, operands[1] };
			}
		}
	}
	else if (mnemonic == "djnz")
	{
		// djnz d 0x10 dddddddd
		return { {0x10}, number_operand_t::offset8, operands[0] };
	}
	else if (mnemonic == "jp")
	{
		assert_operands_is_between_length(operands, 1, 2);
		switch (operands.size())
		{
			case 1:
			{
				// jp nn 0xc3 nnnnnnnn nnnnnnnn
				return { {0xC3}, number_operand_t::direct16, operands[0] };
			}
			case 2:
			{
				// jp cc, nn 11rrr010 nnnnnnnn nnnnnnnn
				byte instruction_byte = encode_condition_operand_instruction(0b11000010, operands[0]);
				return { {instruction_byte}, number_operand_t::direct16, operands[1] };
			}
		}
	}
	else if (mnemonic == "call")
	{
		assert_operands_is_between_length(operands, 1, 2);
		switch (operands.size())
		{
			case 1:
			{
				// call nn 0xcd nnnnnnnn nnnnnnnn
				return { {0xCD}, number_operand_t::direct16, operands[0] };
			}
			case 2:
			{
				// call cc, nn 11rrr100 nnnnnnnn nnnnnnnn
				byte instruction_byte = encode_condition_operand_instruction(0b11000100, operands[0]);
				return { {instruction_byte}, number_operand_t::direct16, operands[1] };
			}
		}
	}
	else if (mnemonic == "ld")
	{
		// current stages of parsing ld
		// - (ix+d)
		// - hl
		// - a
		// - ii
		// - reg8
		// - reg16
		//
		// special cases
		// ld ss, (nn) 0xed 01ss1011 nnnnnnnn nnnnnnnn
		// ld ss, nn 0b 00ss0001 nnnnnnnn nnnnnnnn
		// ld (nn), ss 0xed 01ss1011 nnnnnnnn nnnnnnnn
		//
		// ld ii, (nn) 0xdd/0xfd 0x2a nnnnnnnn nnnnnnnn
		// ld ii, nn 0xdd/0xfd 0x21 nnnnnnnn nnnnnnnn
		// ld (nn), ii 0xdd/0xfd 0x22 nnnnnnnn nnnnnnnn
		//
		// ld hl, (nn) 0x2a nnnnnnnn nnnnnnnn
		// ld a, (nn)  0x3a nnnnnnnn nnnnnnnn
		// ld (nn), a  0x32 nnnnnnnn nnnnnnnn
		// ld (nn), hl 0x22 nnnnnnnn nnnnnnnn
		bytes_t instruction_bytes = encode_no_label(mnemonic, operands);
		return { instruction_bytes, number_operand_t::none, {} };
	}
	// else, not a label instruction
	bytes_t instruction_bytes = encode_no_label(mnemonic, operands);
	return { instruction_bytes, number_operand_t::none, {} };
}

/**
 * Take an entire program and encode it into bytes. Supports labels, comments, db, dw, ds, equ, org.
 *
 * @param program  The input stream containing the program.
 * @return         The encoded bytes representing the program.
 */
bytes_t Assembler::encode_program(std::istream& program)
{
	bytes_t encoded_program {};
	uint16_t current_address = 0;
	std::unordered_map<std::string, uint16_t> label_to_address_map {};
	std::vector<label_gap> label_gaps_to_fill {};
	std::vector<std::string> instructions {};
	for (std::string line; std::getline(program, line); )
	{
		// Label: ld a, b ; comment
		//      ^^       ^^
		//      c|       |s
		//      l|       |l
		//       i       i
		//       s       e

		size_t instruction_start {}, instruction_end {};
		// label parsing
		if (size_t colon_location = line.find(':'); colon_location != line.npos)
		{
			std::string label_name = line.substr(0, colon_location);
			label_to_address_map[label_name] = current_address;
			instruction_start = colon_location + 1;
		}
		else
		{
			instruction_start = 0;
		}

		// comment parsing
		if (size_t semicolon_location = line.find(';'); semicolon_location != line.npos)
		{
			instruction_end = semicolon_location;
		}
		else
		{
			instruction_end = line.length();
		}

		// move start/end depending on whitespace
		while (instruction_start != line.npos && isspace(line[instruction_start]))
		{
			instruction_start++;
		}
		while (instruction_end != 0 && isspace(line[instruction_end - 1]))
		{
			instruction_end--;
		}

		// if there's an instruction, encode that instruction
		if (instruction_start < instruction_end)
		{
			// TODO: increment current_address based on length of instruction
			// TODO: handle unknown label handling for instruction encoding
			// - labels are used for "nn", "(nn)", "d" operands
			// - found in jr, djnz, jp, call, ld instructions
			//   - jr, djnz, take "d" or label
			//   - jp, call take "nn" or label
			//   - ld takes "nn", "(nn)", or label for either operand (technically ld nn, xx is invalid)
			// everything else can be handled normally

			std::string_view instruction { line.substr(instruction_start, instruction_end - instruction_start) };
			auto [mnemonic, operands] = split_instruction(instruction);
			bytes_t encoded_instruction {};
			if (mnemonic == "jr")
			{
				assert_operands_is_between_length(operands, 1, 2);
				switch (operands.size())
				{
					case 1:
					{
						// jr d 0x18 dddddddd
						std::string label { operands[0] };
						encoded_instruction = { 0x18, 0x00 };
						label_gaps_to_fill.push_back({
							static_cast<uint16_t>(current_address + 1),
							label_gap_size::byte,
							label,
						});
						break;
					}
					case 2:
					{
						// jr c, d 001cc000 dddddddd
						std::string label { operands[1] };
						byte instruction_byte = encode_condition_operand_instruction(0x00, operands[0]);
						if (instruction_byte > 0x18)
						{
							throw std::invalid_argument(std::format("jr c, d cannot take condition {}", operands[0]));
						}
						instruction_byte |= 0x20;
						encoded_instruction = { instruction_byte, 0x00 };
						label_gaps_to_fill.push_back({
							static_cast<uint16_t>(current_address + 1),
							label_gap_size::byte,
							label,
						});
						break;
					}
				}
			}
			else if (mnemonic == "djnz")
			{
				// djnz d 0x10 dddddddd
				assert_operands_is_length(operands, 1);
				std::string label { operands[0] };
				encoded_instruction = { 0x10, 0x00 };
				label_gaps_to_fill.push_back({
					static_cast<uint16_t>(current_address + 1),
					label_gap_size::byte,
					label,
				});
			}
			else if (mnemonic == "jp")
			{
				assert_operands_is_between_length(operands, 1, 2);
				switch (operands.size())
				{
					case 1:
					{
						// jp nn 0xc3 nnnnnnnn nnnnnnnn
						std::string label { operands[0] };
						encoded_instruction = { 0xc3, 0x00, 0x00 };
						label_gaps_to_fill.push_back({
							static_cast<uint16_t>(current_address + 1),
							label_gap_size::word,
							label,
						});
						break;
					}
					case 2:
					{
						// jp cc, nn 11rrr010 nnnnnnnn nnnnnnnn
						std::string label { operands[1] };
						byte instruction_byte = encode_condition_operand_instruction(0b11000010, operands[0]);
						encoded_instruction = { instruction_byte, 0x00, 0x00 };
						label_gaps_to_fill.push_back({
							static_cast<uint16_t>(current_address + 1),
							label_gap_size::word,
							label,
						});
						break;
					}
				}
			}
			else if (mnemonic == "call")
			{
				assert_operands_is_between_length(operands, 1, 2);
				switch (operands.size())
				{
					case 1:
					{
						// call nn 0xcd nnnnnnnn nnnnnnnn
						std::string label { operands[0] };
						encoded_instruction = { 0xcd, 0x00, 0x00 };
						label_gaps_to_fill.push_back({
							static_cast<uint16_t>(current_address + 1),
							label_gap_size::word,
							label,
						});
						break;
					}
					case 2:
					{
						// call cc, nn 11rrr100 nnnnnnnn nnnnnnnn
						std::string label { operands[1] };
						byte instruction_byte = encode_condition_operand_instruction(0b11000100, operands[0]);
						encoded_instruction = { instruction_byte, 0x00, 0x00 };
						label_gaps_to_fill.push_back({
							static_cast<uint16_t>(current_address + 1),
							label_gap_size::word,
							label,
						});
						break;
					}
				}
			}
			else if (mnemonic == "ld")
			{
				// current stages of parsing ld
				// - (ix+d)
				// - hl
				// - a
				// - ii
				// - reg8
				// - reg16
				//
				// special cases
				// ld ss, (nn) 0xed 01ss1011 nnnnnnnn nnnnnnnn
				// ld ss, nn 0b 00ss0001 nnnnnnnn nnnnnnnn
				// ld (nn), ss 0xed 01ss1011 nnnnnnnn nnnnnnnn
				//
				// ld ii, (nn) 0xdd/0xfd 0x2a nnnnnnnn nnnnnnnn
				// ld ii, nn 0xdd/0xfd 0x21 nnnnnnnn nnnnnnnn
				// ld (nn), ii 0xdd/0xfd 0x22 nnnnnnnn nnnnnnnn
				//
				// ld hl, (nn) 0x2a nnnnnnnn nnnnnnnn
				// ld a, (nn)  0x3a nnnnnnnn nnnnnnnn
				// ld (nn), a  0x32 nnnnnnnn nnnnnnnn
				// ld (nn), hl 0x22 nnnnnnnn nnnnnnnn
				encoded_instruction = encode_no_label(mnemonic, operands);
			}
			else
			{
				encoded_instruction = encode_no_label(mnemonic, operands);
			}
			current_address += encoded_instruction.size();
			encoded_program.append_range(encoded_instruction);
		}
	}

	// fill in gaps left by instructions that take labels
	for (label_gap gap : label_gaps_to_fill)
	{
		switch (gap.size)
		{
			case label_gap_size::byte:
			{
				uint16_t start_address = gap.address - 1; // jr/djnz instructions are 1 byte + jump offset
				uint16_t end_address = label_to_address_map.at(gap.label);
				encoded_program[gap.address] = get_jump_offset_byte(start_address, end_address);
				break;
			}
			case label_gap_size::word:
			{
				uint16_t address = label_to_address_map.at(gap.label);
				byte address_hi = address >> 8;
				byte address_lo = address & 0xFF;
				encoded_program[gap.address] = address_lo;
				encoded_program[gap.address + 1] = address_hi;
				break;
			}
		}
	}
	return encoded_program;
}

/**
 * Write the given bytes to memory, starting at the current memory pointer and advancing the pointer with each byte written.
 *
 * @param bytes  The bytes to write to memory.
 */
void Assembler::write_all(bytes_t bytes)
{
	for (auto byte : bytes)
	{
		memory->write8(mem_ptr, byte);
		mem_ptr++;
	}
}
