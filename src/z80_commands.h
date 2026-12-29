#ifndef __Z80_NAMESPACE_H__
#define __Z80_NAMESPACE_H__

#include <cstdint>
#include "memory.h"

typedef uint8_t byte;
typedef uint16_t word;

// Register location in register array
enum register_pos {
	r_a,       // 0
	r_f,       // 1
	r_b,       // 2
	r_c,       // 3
	r_d,       // 4
	r_e,       // 5
	r_h,       // 6
	r_l,       // 7
	r_a_prime, // 8
	r_f_prime, // 9
	r_b_prime, // 10
	r_c_prime, // 11
	r_d_prime, // 12
	r_e_prime, // 13
	r_h_prime, // 14
	r_l_prime  // 15
};

enum class condition_t : byte
{
	nz, // not zero
	z,  // zero
	nc, // not carry
	c,  // carry
	po, // parity odd ; not parity/overflow
	pe, // parity even ; parity/overflow
	p,  // sign positive ; not sign 
	m   // sign negative ; sign
};

struct FLAGS
{
	bool sign           = false;
	bool zero           = false;
	bool halfcarry      = false;
	bool parityoverflow = false;
	bool addsubtract    = false;
	bool carry          = false;
	void set_sign();
	void set_zero();
	void set_halfcarry();
	void set_parityoverflow();
	void set_addsubtract();
	void set_carry();
	byte result();
};

void z80_adc(byte* reg1, byte* reg2, FLAGS* flags);                                       // Add adding carry flag to reg1
void z80_add(byte* reg1, byte* reg2, FLAGS* flags);                                       // Add register adding to register reg1
void z80_add(byte* reg, byte value, FLAGS* flags);                                        // Add value to reg
void z80_add_word(word* reg1, word* reg2, FLAGS* flags);                                  // Add two registers together
void z80_add_word(word* reg, word value, FLAGS* flags);                                   // Add register and value
void z80_and(byte* reg1, byte* reg2, FLAGS* flags);                                       // Set register a to register a and reg
void z80_and(byte* reg, byte value, FLAGS* flags);                                        // Set register a to register a and value
void z80_call(word* pc, word* sp, word nn, Memory* memory);                               // Push pc onto stack, jump to address
void z80_call(word* pc, word* sp, condition_t cc, word nn, Memory* memory, FLAGS* flags); // Conditional push pc onto stack, jump to address
void z80_ccf(FLAGS* flags);                                                               // Flip the Carry flag bit
void z80_cpl(byte* reg1, FLAGS* flags);                                                   // Invert register
void z80_dec8(byte* reg, FLAGS* flags);                                                   // Decrement 8 bit register reg
void z80_dec16(word* registers);                                                          // Decrement 16 bit register
void z80_djnz(byte* reg, word* pc, int jmp);                                              // Decrement register and if result is zero, increment pc by jump amount
void z80_ex(word* reg, word* reg_p);                                                      // Swap one 16 bit register pair with their prime
void z80_exx(word* BC, word* BC_p, word* DE, word* DE_p, word* HL, word* HL_p);           // Swap each 16 bit register pair with their prime
void z80_halt(bool* running);                                                             // Updates running flag so program will stop
void z80_inc8(byte* reg, FLAGS* flags);                                                   // Increment 8 bit register
void z80_inc16(word* registers);                                                          // Increment a 16 bit register
void z80_jp(word* pc, word nn);                                                           // Jump to address
void z80_jp(word* pc, word* reg);                                                         // Jump to address based on register contents
void z80_jp(word* pc, condition_t cc, word nn, FLAGS* flags);  		          		      // Conditional jump to address
void z80_jr(word* pc, int  jmp);                                                          // Add jmp to pc and jump to that location
void z80_jr(word* pc, condition_t c, int  jmp, FLAGS* flags);                             // Add jmp to pc and jump to that location, flags dependent
void z80_ld(byte* to, byte* from);                                                        // Load register from to register to
void z80_ld_value(byte* reg, byte value);                                                 // Load value into register reg
void z80_ld(word* register16, byte upper_memory, byte lower_memory);                      // Load 16bit register with upper and lower memory values
void z80_ld_value(word* reg, word value);                                                 // Load 16 bit value into 16 bit register
void z80_ld(word* reg1, word reg2);                                                       // Load 16 bit register into 16 bit register
void z80_nop();                                                                           // Do nothing.
void z80_or(byte* reg1, byte* reg2, FLAGS* flags);                                        // Register a becomes register a | register reg
void z80_or(byte* reg, byte value, FLAGS* flags);                                         // Register a becomes register a | byte value
void z80_pop(word *sp, byte *reg1, byte* reg2, Memory* memory);                           // Pop two registers to memory as specified by sp
void z80_push(word *sp, byte *reg1, byte* reg2, Memory* memory);                          // Push two registers to memory as specified by sp
void z80_ret(word* sp, word* pc, Memory* memory);                                         // Pop pc off of stack and jump to there
void z80_ret(word* pc, word* sp, condition_t cc, Memory* memory, FLAGS* flags);           // Conditional pop pc off of stack and jump to there
void z80_rlca(byte* reg, FLAGS* flags);                                                   // Rotate register 1 bit left. Bit 7 is copied to carry flag and bit 0.
void z80_rla(byte* reg, FLAGS* flags);                                                    // Rotate register 1 bit left. Bit 7 is carried to the carry flag and the old carry flag is carried to bit 7
void z80_rrca(byte* reg, FLAGS* flags);                                                   // Rotate register 1 bit right. Bit 0 is copied to the carry flag and bit 7
void z80_rra(byte* reg, FLAGS* flags);                                                    // Rotate register 1 bit right. Bit 0 is caried to the carry flag and the old carry flag is carried to bit 7
void z80_rst(word* pc, word* new_pc, word*, word* sp, Memory* memory);                    // Push PC to the stack and set PC to the new_PC
void z80_sbc(byte* reg1, byte* reg2, FLAGS* flags);                                       // Subtract reg2 and carry flag from reg1
void z80_scf(FLAGS *flags);                                                               // Set carry flag
void z80_sub(byte* reg1, byte* reg2, FLAGS* flags);                                       // Subtract value of reg from register a
void z80_sub(byte* reg, byte value, FLAGS* flags);                                        // Subtract value from register a
void z80_xor(byte* reg1, byte* reg2, FLAGS* flags);                                       // Register a xor reg
void z80_xor(byte* reg, byte value, FLAGS* flags);                                        // Register a xor value

#endif
