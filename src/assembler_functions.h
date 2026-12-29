#ifndef __ASSEMBLER_FUNCTIONS_H__
#define __ASSEMBLER_FUNCTIONS_H__
#include "assembler.h"
#include <cassert>
#include <string_view>

byte map_string_to_id(string_to_id_map_t string_to_id, std::string_view string);
byte reg8_to_id(std::string_view reg8);
byte reg16_to_id(std::string_view reg16);
byte condition_to_id(std::string_view condition);

std::pair<mnemonic_t, operands_t> split_instruction(std::string_view instruction);
void assert_operands_is_length(operands_t& operands, size_t length);
void assert_operands_is_between_length(operands_t& operands, size_t low, size_t high);

int encode_number(std::string_view number_string);
byte offset_to_byte(int offset);
byte encode_number_offset8(std::string_view offset_number8);
byte encode_number_reljumpoffset8(std::string_view reljumpoffset_number8);
byte encode_number8(std::string_view number8);
std::pair<byte, byte> encode_number16(std::string_view number16);
byte get_jump_offset_byte(uint16_t start_address, uint16_t end_address);

void push_back_number8(bytes_t& bytes, std::string_view number8);
void push_back_number16(bytes_t& bytes, std::string_view number16);
void push_back_indirect16(bytes_t& bytes, std::string_view number_string16);
void push_back_offset8(bytes_t& bytes, std::string_view index_reg_string);
void push_back_reljumpoffset8(bytes_t& bytes, std::string_view reljumpoffset8);

byte get_index_reg_byte(char index_reg);
void push_back_index_reg_byte(bytes_t& bytes, std::string_view index_reg_string);
void push_back_index_reg_byte_indirect(bytes_t& bytes, std::string_view index_reg_string);

bytes_t encode_from_lookup(string_to_bytes_map_t lookup_table, std::string_view key);
bytes_t encode_1_reg8_operand_instruction(bytes_t& opcode_bytes, std::string_view operand);
byte encode_condition_operand_instruction(byte opcode, std::string_view condition);
bytes_t encode_bit_manip_instruction(bytes_t& opcode_bytes, std::string_view operand1, std::string_view operand2);

#endif
