#ifndef _6502_DISASM_H__
#define _6502_DISASM_H__

#include <stdio.h>
#include <stdint.h>

/*
 *  holds the buffer of the file
 *  contents in bytes.
 */
extern uint8_t* buff;

/* @brief:
 * the core of the _6502_DISASM_H__ header.
 * takes a file name as argument
 */
void run(const char* file_name);

/* disassembles single cpu instruction */
void handleNES(uint8_t* buff, long file_len, FILE* src_file);

#endif // !_6502_DISASM_H__
