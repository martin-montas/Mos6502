#ifndef _6502_DISASM_H__
#define _6502_DISASM_H__

#include <stdio.h>
#include <stdint.h>

/*
 *  holds the buffer of the file
 *  contents in bytes.
 */
extern uint8_t* buff;

/*
 * the core of the _6502_DISASM_H__ header.
 * takes a file name as argument
 */
void run(const char* file_name);

#endif // !_6502_DISASM_H__
