#ifndef __ASSEMBLER_H__
#define __ASSEMBLER_H__

#include <cstdint>
#include <istream>
#include <string_view>
#include <unordered_map>
#include <vector>
#include "memory.h"

typedef uint8_t byte;
typedef std::vector<byte> bytes_t;
typedef std::string_view mnemonic_t;
typedef std::vector<std::string_view> operands_t;
typedef std::unordered_map<std::string_view, byte> string_to_id_map_t;
typedef std::unordered_map<std::string_view, bytes_t> string_to_bytes_map_t;

class Assembler
{
	private:
		uint16_t mem_ptr;
		Memory* memory;
	public:
		Assembler(Memory *memory);
		// TODO: encode_instruction should just take instruction or be internal,
		// have differently named function break it apart and take the mnemonic + operands
		bytes_t encode_instruction(mnemonic_t mnemonic, operands_t operands);
		bytes_t encode_program(std::istream& program);
		void write_all(bytes_t bytes);
};

#endif
