#ifndef _INSTRUCTIONS_H__
#define _INSTRUCTIONS_H__

#include <stdio.h>
#include <stdint.h>
#include "vector.h"

/* Amount of opocde on the processor */
#define NUMBER_OPCODES 256

/* holds array that has labels */
extern Array a;

/* Exceptions for cycle counting */
#define CYCLES_CROSS_PAGE_ADDS_ONE   (1 << 0)
#define CYCLES_BRANCH_TAKEN_ADDS_ONE (1 << 1)

/* The 6502's 13 addressing modes */
typedef enum {
    IMMED = 0, /* Immediate */
    ABSOL,     /* Absolute */
    ZEROP,     /* Zero Page */
    IMPLI,     /* Implied */
    INDIA,     /* Indirect Absolute */
    ABSIX,     /* Absolute indexed with X */
    ABSIY,     /* Absolute indexed with Y */
    ZEPIX,     /* Zero page indexed with X */
    ZEPIY,     /* Zero page indexed with Y */
    INDIN,     /* Indexed indirect (with X) */
    ININD,     /* Indirect indexed (with Y) */
    RELAT,     /* Relative */
    ACCUM      /* Accumulator */
} addressing_mode_e;

typedef struct opcode_s {
    uint8_t           number;            /* Number of the opcode */
    const char*       mnemonic;          /* Index in the name table */
    addressing_mode_e addressing;        /* Addressing mode */
    unsigned int      cycles;            /* Number of cycles */
    unsigned int      cycles_exceptions; /* Mask of cycle-counting exceptions */
    int               ins_byte;
} opcode_t;

/* Opcode table */
extern opcode_t g_opcode_table[NUMBER_OPCODES];

/* calculate branch address */
uint16_t calculate_branch(uint16_t pc, uint8_t offset);

/* handles nes roms */
void handle_NES(uint8_t* buff, long len);

/* disassembles single cpu instruction */
uint16_t dis_start(uint8_t* buff, uint16_t pc);

/* reads a the whole binary and find instructions with labels */
uint16_t labels_handler(uint8_t* buff, uint16_t pc);

/* starts importants variables for disassemble class */
void disassemble_init();

#endif // _INSTRUCTIONS_H__
