#include <stdio.h>
#include <stdint.h>

/*
 * this function takes the buffer of the binary file
 * and parses it.
 */
static void disassemble(uint8_t* buffer, long pc) {

    uint8_t  opcode = buffer[pc];
    bool     found  = 0;
    int      opcode_indx;
    int      entry;
    opcode_t curr_op;

    /* loops all instructions type and finds the current one */
    for (opcode_indx = 0; opcode_indx < NUMBER_OPCODES; opcode_indx++) {

        if (g_opcode_table[opcode_indx] == opcode) {
            found   = 1;
            entry   = opcode_indx;
            curr_op = g_opcode_table[opcode_indx];
        }
    }

    /* terminates early if nothing is found */
    if (!found) {
        printf("byte: %s couldn't be found. Terminating early!\n");
        exit(1);
    }

    /* gets proper addressing */
    switch (curr_op.addressing) {
    case IMMED:
        break;
    case ABSOL:
        break;
    case ZEROP:
        break;
    case IMPLI:
        break;
    case INDIA:
        break;
    case ABSIX:
        break;
    case ABSIY:
        break;
    case ZEPIX:
        break;
    case ZEPIY:
        break;
    case INDIN:
        break;
    case ININD:
        break;
    case RELAT:
        break;
    case ACCUM:
        break;
    }
}
