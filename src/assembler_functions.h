#ifndef __ASSEMBLER_FUNCTIONS_H__
#define __ASSEMBLER_FUNCTIONS_H__
#include "assembler.h"
#include <cassert>
#include <string_view>
#include <unordered_map>
#include <vector>

uint8_t map_reg_to_id(std::unordered_map<std::string_view, uint8_t> reg_to_id, std::string_view reg);
uint8_t reg8_to_id(std::string_view reg8);
uint8_t reg16_to_id(std::string_view reg16);

std::vector<std::string_view> get_operands(std::string_view instruction, size_t end_of_mnemonic);
void assert_operands_is_length(std::vector<std::string_view>& operands, size_t length);
void assert_operands_is_between_length(std::vector<std::string_view>& operands, size_t low, size_t high);

int encode_number(std::string_view number_string);
uint8_t encode_number_offset8(std::string_view offset_number8);
uint8_t encode_number8(std::string_view number8);
std::pair<uint8_t, uint8_t> encode_number16(std::string_view number16);
void push_back16(bytes_t& bytes, std::string_view number16);
void push_back16_indirect(bytes_t& bytes, std::string_view number_string16);
void push_back8_offset(bytes_t& bytes, std::string_view index_reg_string);

uint8_t get_index_reg_byte(char index_reg);
void push_back_index_reg_byte(bytes_t& bytes, std::string_view index_reg_string);
void push_back_index_reg_byte_indirect(bytes_t& bytes, std::string_view index_reg_string);

bytes_t encode_0_operand_instruction(std::string_view instruction);

#endif
