#ifndef __TEST__MEMORY_H__
#define __TEST__MEMORY_H__

#include <gtest/gtest.h>
#include <utility>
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

enum class condition_status_t : bool
{
	condition_is_met = true,
	condition_is_not_met = false,
};

typedef std::pair<condition_t, condition_status_t> flag_test_case;

const flag_test_case cc_params[16]
{
	{ condition_t::nz, condition_status_t::condition_is_met },
	{ condition_t::nz, condition_status_t::condition_is_not_met },
	{ condition_t::z, condition_status_t::condition_is_met },
	{ condition_t::z, condition_status_t::condition_is_not_met },
	{ condition_t::nc, condition_status_t::condition_is_met },
	{ condition_t::nc, condition_status_t::condition_is_not_met },
	{ condition_t::c, condition_status_t::condition_is_met },
	{ condition_t::c, condition_status_t::condition_is_not_met },
	{ condition_t::po, condition_status_t::condition_is_met },
	{ condition_t::po, condition_status_t::condition_is_not_met },
	{ condition_t::pe, condition_status_t::condition_is_met },
	{ condition_t::pe, condition_status_t::condition_is_not_met },
	{ condition_t::p, condition_status_t::condition_is_met },
	{ condition_t::p, condition_status_t::condition_is_not_met },
	{ condition_t::m, condition_status_t::condition_is_met },
	{ condition_t::m, condition_status_t::condition_is_not_met },
};

std::string flag_test_case_to_name(testing::TestParamInfo<flag_test_case> info)
{
	auto [cc, condition_is_met] = info.param;
	std::string name {};
	switch (cc)
	{
        case condition_t::nz:
			name += "nz";
			break;
        case condition_t::z:
			name += "z";
			break;
        case condition_t::nc:
			name += "nc";
			break;
        case condition_t::c:
			name += "c";
			break;
        case condition_t::po:
			name += "po";
			break;
        case condition_t::pe:
			name += "pe";
			break;
        case condition_t::p:
			name += "p";
			break;
        case condition_t::m:
			name += "m";
			break;
	}
	switch (condition_is_met)
	{

        case condition_status_t::condition_is_met:
			name += "_condition_is_met";
			break;
        case condition_status_t::condition_is_not_met:
			name += "_condition_is_not_met";
			break;
	}
	return name;
}

class Z80_FLAG_COMMANDS : public testing::TestWithParam<flag_test_case>
{
	protected:
		Memory mem;
		Z80 z80 { &mem };
		FLAGS flags;
		condition_t cc;
		bool condition_is_met;
		word sp, pc;
		byte reg1, reg2;
		word reg3, reg4;

		Z80_FLAG_COMMANDS();
};

Z80_FLAG_COMMANDS::Z80_FLAG_COMMANDS()
{
	flag_test_case test_case = GetParam();
	cc = test_case.first;
	condition_is_met = static_cast<bool>(test_case.second);
	switch (cc)
	{
        case condition_t::nz:
			flags.zero = !condition_is_met;
			break;
        case condition_t::z:
			flags.zero = condition_is_met;
			break;
        case condition_t::nc:
			flags.carry = !condition_is_met;
			break;
        case condition_t::c:
			flags.carry = condition_is_met;
			break;
        case condition_t::po:
			flags.parityoverflow = !condition_is_met;
			break;
        case condition_t::pe:
			flags.parityoverflow = condition_is_met;
			break;
        case condition_t::p:
			flags.sign = !condition_is_met;
			break;
        case condition_t::m:
			flags.sign = condition_is_met;
			break;
	}
}

class Z80_INSTRUCT : public testing::Test
{
	protected:
		Memory mem;
		Z80 z80 { &mem };
		INSTRUCTION instruction;
		uint8_t f;
};

#endif
