#ifndef __Z80_NAMESPACE_H__
#define __Z80_NAMESPACE_H__

#include <cstdint>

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
	void reset_sign();
	void reset_zero();
	void reset_halfcarry();
	void reset_parityoverflow();
	void reset_addsubtract();
	void reset_carry();
	byte result();
};

void z80_add(byte* modify, byte* adding, FLAGS* flags); // Add register adding to register modify
void z80_add(byte* reg, byte value, FLAGS* flags);         // Add value to reg
void z80_and(byte* reg1, byte* reg2, FLAGS* flags);                                               // Set register a to register a and reg
void z80_and(byte* reg, byte value, FLAGS* flags);                                                // Set register a to register a and value
void z80_dec8(byte* reg, FLAGS* flags);                                                           // Decrement 8 bit register reg
void z80_dec16(word* registers, FLAGS* flags);                                                    // Decrement 16 bit register
void z80_halt(bool* running);                                                                     // Updates running flag so program will stop
void z80_inc8(byte* reg, FLAGS* flags);                                                           // Increment 8 bit register
void z80_inc16(word* registers, FLAGS* flags);                                                    // Increment a 16 bit register
void z80_ld(byte* to, byte* from);                                                                // Load register from to register to
void z80_ld_value(byte* reg, byte value);                                                         // Load value into register reg
void z80_ld(word* register16, byte upper_memory, byte lower_memory);                              // Load 16bit register with upper and lower memory values
void z80_nop();                                                                                   // Do nothing.
void z80_or(byte* reg1, byte* reg2, FLAGS* flags);                                                // Register a becomes register a | register reg
void z80_or(byte* reg, byte value, FLAGS* flags);                                                 // Register a becomes register a | byte value
void z80_sub(byte* reg1, byte* reg2, FLAGS* flags);         // Subtract value of reg from register a
void z80_sub(byte* reg, byte value, FLAGS* flags);         // Subtract value from register a
void z80_xor(byte* reg1, byte* reg2, FLAGS* flags);                                               // Register a xor reg
void z80_xor(byte* reg, byte value, FLAGS* flags);                                                // Register a xor value

#endif
