SRC_DIR := ./disasm_6502/

CXX := gcc
CXXFLAGS := 
LDFLAGS := 

COMMON_OBJS := main.o parser.o disassembler.o instructions.o \

disasm_mos: $(COMMON_OBJS)
	$(CXX) $^ -g -o $@ $(LDFLAGS)

# =====================================================
# COMPILATION RULES
# =====================================================
main.o: $(SRC_DIR)main.c
	$(CXX) -c $< $(CXXFLAGS)

parser.o: $(SRC_DIR)parser.c $(SRC_DIR)parser.h
	$(CXX) -c $< $(CXXFLAGS)
 
disassembler.o: $(SRC_DIR)disasm.c $(SRC_DIR)disasm.h
	$(CXX) -c $< $(CXXFLAGS)
 
instructions.o: $(SRC_DIR)instructions.c $(SRC_DIR)instructions.h
	$(CXX) -c $< $(CXXFLAGS)

# =====================================================
# UTILITIES
# =====================================================

clean:
	rm -f *.o disasm_mos

format:
	find . \( -name "*.cpp" -o -name "*.hpp" \) | \
	xargs clang-format -style=llvm -i

lint:
	cpplint $(shell find . \( -name "*.c" -o -name "*.h" \))

count:
	find . \( -name "*.c" -o -name "*.h"  \) | xargs wc -l


.PHONY: clean format lint
