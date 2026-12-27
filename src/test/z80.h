#ifndef __TEST__MEMORY_H__
#define __TEST__MEMORY_H__

#include <gtest/gtest.h>
#include "../z80.h"
#include "../z80_commands.h"
#include "../memory.h"

class Z80_COMMANDS : public testing::Test
{
	protected:
		Memory mem;
		Z80 z80 { &mem };
		FLAGS flags;
		word sp, pc;
		byte reg1, reg2;
		word reg3, reg4;
};

class Z80_INSTRUCT : public testing::Test
{
	protected:
		Memory mem;
		Z80 z80 { &mem };
		INSTRUCTION instruction;
		uint8_t f;
};

#endif
