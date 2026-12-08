CC=g++
CFLAGS=-std=c++23 -Wall -Wextra
TEST_CFLAGS=-g
LDFLAGS=
TEST_LDFLAGS=-lgtest -lgtest_main -lpthread

<<<<<<< HEAD
emulator: object/memory.o object/assembler_functions.o object/assembler.o object/z80.o object/main.o
	$(CC) $(CFLAGS) $^ $(LDFLAGS) -o $@

test_emulator: object/test_memory_def.o object/test_memory.o object/test_assembler_functions_def.o object/test_assembler_def.o object/test_assembler.o object/test_z80_def.o object/test_z80.o object/test_main.o
=======
emulator: object/memory.o object/assembler.o object/z80_commands.o object/z80.o object/main.o
	$(CC) $(CFLAGS) $^ $(LDFLAGS) -o $@

test_emulator: object/test_memory_def.o object/test_memory.o object/test_assembler_def.o object/test_assembler.o object/test_z80_def.o object/test_z80_commands.o object/test_z80.o object/test_main.o
>>>>>>> z80
	$(CC) $(CFLAGS) $(TEST_CFLAGS) $^ $(LDFLAGS)$(TEST_LDFLAGS) -o $@

object/main.o: src/main.cpp
	$(CC) $(CFLAGS) -c $^ $(LDFLAGS) -o $@

object/assembler_functions.o: src/assembler_functions.cpp
	$(CC) $(CFLAGS) -c $^ $(LDFLAGS) -o $@

object/assembler.o: src/assembler.cpp
	$(CC) $(CFLAGS) -c $^ $(LDFLAGS) -o $@

object/z80.o: src/z80.cpp
	$(CC) $(CFLAGS) -c $^ $(LDFLAGS) -o $@

object/memory.o: src/memory.cpp
	$(CC) $(CFLAGS) -c $^ $(LDFLAGS) -o $@

object/z80_commands.o: src/z80_commands.cpp
	$(CC) $(CFLAGS) -c $^ $(LDFLAGS) -o $@

object/test_main.o: src/test/main.cpp
	$(CC) $(CFLAGS) $(TEST_CFLAGS) -c $^ $(LDFLAGS) $(TEST_LDFLAGS) -o $@

object/test_assembler_functions_def.o: src/assembler_functions.cpp
	$(CC) $(CFLAGS) $(TEST_CFLAGS) -c $^ $(LDFLAGS) -o $@

object/test_assembler_def.o: src/assembler.cpp
	$(CC) $(CFLAGS) $(TEST_CFLAGS) -c $^ $(LDFLAGS) -o $@

object/test_assembler.o: src/test/assembler.cpp
	$(CC) $(CFLAGS) $(TEST_CFLAGS) -c $^ $(LDFLAGS) $(TEST_LDFLAGS) -o $@

object/test_memory_def.o: src/memory.cpp
	$(CC) $(CFLAGS) $(TEST_CLFAGS) -c $^ $(LDFLAGS) -o $@

object/test_memory.o: src/test/memory.cpp
	$(CC) $(CFLAGS) $(TEST_CFLAGS) -c $^ $(LDFLAGS) $(TEST_LDFLAGS) -o $@

object/test_z80_commands.o: src/z80_commands.cpp
	$(CC) $(CFLAGS) $(TEST_CLFAGS) -c $^ $(LDFLAGS) -o $@

object/test_z80_def.o: src/z80.cpp
	$(CC) $(CFLAGS) $(TEST_CLFAGS) -c $^ $(LDFLAGS) -o $@

object/test_z80.o: src/test/z80.cpp
	$(CC) $(CFLAGS) $(TEST_CFLAGS) -c $^ $(LDFLAGS)$(TEST_LDFLAGS) -o $@

.PHONY: clean
clean:
	@rm object/*
