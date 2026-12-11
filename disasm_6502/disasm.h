#ifndef _6502_DISASM_H__
#define _6502_DISASM_H__

#include <stdio.h>
#include <stdint.h>

// the core of the _6502_DISASM_H__ header.
// takes a file name as argument
//
void run(const char* file_name);

//
// parses the file and returns a a
// pointer to heap memory
uint8_t* parse_file(const char* file_name);

#endif // !_6502_DISASM_H__
