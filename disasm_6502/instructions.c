#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "instructions.h"
#include "vector.h"

opcode_t g_opcode_table[NUMBER_OPCODES] = {
    /* Unofficial NOP */
    {0x1A, "NOP", IMPLI, 2, 0},
    {0x3A, "NOP", IMPLI, 2, 0},
    {0x5A, "NOP", IMPLI, 2, 0},
    {0x7A, "NOP", IMPLI, 2, 0},
    {0xDA, "NOP", IMPLI, 2, 0},
    {0xFA, "NOP", IMPLI, 2, 0},

    {0x80, "NOP", IMMED, 2, 0},
    {0x82, "NOP", IMMED, 2, 0},
    {0x89, "NOP", IMMED, 2, 0},
    {0xC2, "NOP", IMMED, 2, 0},
    {0xE2, "NOP", IMMED, 2, 0},

    {0x04, "NOP", ZEROP, 3, 0},
    {0x44, "NOP", ZEROP, 3, 0},
    {0x64, "NOP", ZEROP, 3, 0},

    {0x14, "NOP", ZEPIX, 4, 0},
    {0x34, "NOP", ZEPIX, 4, 0},
    {0x54, "NOP", ZEPIX, 4, 0},
    {0x74, "NOP", ZEPIX, 4, 0},
    {0xD4, "NOP", ZEPIX, 4, 0},
    {0xF4, "NOP", ZEPIX, 4, 0},

    {0x0C, "NOP", ABSOL, 4, 0},

    {0x1C, "NOP", ABSIX, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0x3C, "NOP", ABSIX, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0x5C, "NOP", ABSIX, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0x7C, "NOP", ABSIX, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0xDC, "NOP", ABSIX, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0xFC, "NOP", ABSIX, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    /* SLO */
    {0x03, "SLO", INDIN, 8, 0},
    {0x07, "SLO", ZEROP, 5, 0},
    {0x0F, "SLO", ABSOL, 6, 0},
    {0x13, "SLO", ININD, 8, 0},
    {0x17, "SLO", ZEPIX, 6, 0},
    {0x1B, "SLO", ABSIY, 7, 0},
    {0x1F, "SLO", ABSIX, 7, 0},
    /* RLA */
    {0x23, "RLA", INDIN, 8, 0},
    {0x27, "RLA", ZEROP, 5, 0},
    {0x2F, "RLA", ABSOL, 6, 0},
    {0x33, "RLA", ININD, 8, 0},
    {0x37, "RLA", ZEPIX, 6, 0},
    {0x3B, "RLA", ABSIY, 7, 0},
    {0x3F, "RLA", ABSIX, 7, 0},
    /* SRE */
    {0x43, "SRE", INDIN, 8, 0},
    {0x47, "SRE", ZEROP, 5, 0},
    {0x4F, "SRE", ABSOL, 6, 0},
    {0x53, "SRE", ININD, 8, 0},
    {0x57, "SRE", ZEPIX, 6, 0},
    {0x5B, "SRE", ABSIY, 7, 0},
    {0x5F, "SRE", ABSIX, 7, 0},

    /* RRA */
    {0x63, "RRA", INDIN, 8, 0},
    {0x67, "RRA", ZEROP, 5, 0},
    {0x6F, "RRA", ABSOL, 6, 0},
    {0x73, "RRA", ININD, 8, 0},
    {0x77, "RRA", ZEPIX, 6, 0},
    {0x7B, "RRA", ABSIY, 7, 0},
    {0x7F, "RRA", ABSIX, 7, 0},

    /* SAX */
    {0x83, "SAX", INDIN, 6, 0},
    {0x87, "SAX", ZEROP, 3, 0},
    {0x8F, "SAX", ABSOL, 4, 0},
    {0x97, "SAX", ZEPIY, 4, 0},

    /* LAX */
    {0xA3, "LAX", INDIN, 6, 0},
    {0xA7, "LAX", ZEROP, 3, 0},
    {0xAF, "LAX", ABSOL, 4, 0},
    {0xB3, "LAX", ININD, 5, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0xB7, "LAX", ZEPIY, 4, 0},
    {0xBF, "LAX", ABSIY, 4, CYCLES_CROSS_PAGE_ADDS_ONE},

    /* DCP */
    {0xC3, "DCP", INDIN, 8, 0},
    {0xC7, "DCP", ZEROP, 5, 0},
    {0xCF, "DCP", ABSOL, 6, 0},
    {0xD3, "DCP", ININD, 8, 0},
    {0xD7, "DCP", ZEPIX, 6, 0},
    {0xDB, "DCP", ABSIY, 7, 0},
    {0xDF, "DCP", ABSIX, 7, 0},

    /* ISC */
    {0xE3, "ISC", INDIN, 8, 0},
    {0xE7, "ISC", ZEROP, 5, 0},
    {0xEF, "ISC", ABSOL, 6, 0},
    {0xF3, "ISC", ININD, 8, 0},
    {0xF7, "ISC", ZEPIX, 6, 0},
    {0xFB, "ISC", ABSIY, 7, 0},
    {0xFF, "ISC", ABSIX, 7, 0},

    /* ANC */
    {0x0B, "ANC", IMMED, 2, 0},
    {0x2B, "ANC", IMMED, 2, 0},

    /* ALR */
    {0x4B, "ALR", IMMED, 2, 0},

    /* ARR */
    {0x6B, "ARR", IMMED, 2, 0},

    /* XAA - unstable */
    {0x8B, "XAA", IMMED, 2, 0},

    /* LAX immediate - unstable */
    {0xAB, "LAX", IMMED, 2, 0},

    /* AXS */
    {0xCB, "AXS", IMMED, 2, 0},

    /* SBC unofficial duplicate */
    {0xEB, "SBC", IMMED, 2, 0},

    /* AHX - unstable */
    {0x93, "AHX", ININD, 6, 0},
    {0x9F, "AHX", ABSIY, 5, 0},

    /* TAS - unstable */
    {0x9B, "TAS", ABSIY, 5, 0},

    /* SHY - unstable */
    {0x9C, "SHY", ABSIX, 5, 0},

    /* SHX - unstable */
    {0x9E, "SHX", ABSIY, 5, 0},

    /* LAS - unstable */
    {0xBB, "LAS", ABSIY, 4, CYCLES_CROSS_PAGE_ADDS_ONE},

    /* KIL / JAM */
    {0x02, "KIL", IMPLI, 2, 0},
    {0x12, "KIL", IMPLI, 2, 0},
    {0x22, "KIL", IMPLI, 2, 0},
    {0x32, "KIL", IMPLI, 2, 0},
    {0x42, "KIL", IMPLI, 2, 0},
    {0x52, "KIL", IMPLI, 2, 0},
    {0x62, "KIL", IMPLI, 2, 0},
    {0x72, "KIL", IMPLI, 2, 0},
    {0x92, "KIL", IMPLI, 2, 0},
    {0xB2, "KIL", IMPLI, 2, 0},
    {0xD2, "KIL", IMPLI, 2, 0},
    {0xF2, "KIL", IMPLI, 2, 0},

    {0x69, "ADC", IMMED, 2, 0}, /* ADC */
    {0x65, "ADC", ZEROP, 3, 0},
    {0x75, "ADC", ZEPIX, 4, 0},
    {0x6D, "ADC", ABSOL, 4, 0},
    {0x7D, "ADC", ABSIX, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0x79, "ADC", ABSIY, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0x61, "ADC", INDIN, 6, 0},
    {0x71, "ADC", ININD, 5, CYCLES_CROSS_PAGE_ADDS_ONE},

    {0x29, "AND", IMMED, 2, 0}, /* AND */
    {0x25, "AND", ZEROP, 3, 0},
    {0x35, "AND", ZEPIX, 4, 0},
    {0x2D, "AND", ABSOL, 4, 0},
    {0x3D, "AND", ABSIX, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0x39, "AND", ABSIY, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0x21, "AND", INDIN, 6, 0},
    {0x31, "AND", ININD, 5, CYCLES_CROSS_PAGE_ADDS_ONE},

    {0x0A, "ASL", ACCUM, 2, 0}, /* ASL */
    {0x06, "ASL", ZEROP, 5, 0},
    {0x16, "ASL", ZEPIX, 6, 0},
    {0x0E, "ASL", ABSOL, 6, 0},
    {0x1E, "ASL", ABSIX, 7, 0},

    {0x90, "BCC", RELAT, 2, CYCLES_CROSS_PAGE_ADDS_ONE | CYCLES_BRANCH_TAKEN_ADDS_ONE}, /* BCC */
    {0xB0, "BCS", RELAT, 2, CYCLES_CROSS_PAGE_ADDS_ONE | CYCLES_BRANCH_TAKEN_ADDS_ONE}, /* BCS */
    {0xF0, "BEQ", RELAT, 2, CYCLES_CROSS_PAGE_ADDS_ONE | CYCLES_BRANCH_TAKEN_ADDS_ONE}, /* BEQ */
    {0x24, "BIT", ZEROP, 3, 0},                                                         /* BIT */
    {0x2C, "BIT", ABSOL, 4, 0},

    {0x30, "BMI", RELAT, 2, CYCLES_CROSS_PAGE_ADDS_ONE | CYCLES_BRANCH_TAKEN_ADDS_ONE}, /* BMI */
    {0xD0, "BNE", RELAT, 2, CYCLES_CROSS_PAGE_ADDS_ONE | CYCLES_BRANCH_TAKEN_ADDS_ONE}, /* BNE */
    {0x10, "BPL", RELAT, 2, CYCLES_CROSS_PAGE_ADDS_ONE | CYCLES_BRANCH_TAKEN_ADDS_ONE}, /* BPL */
    {0x00, "BRK", IMPLI, 7, 0},                                                         /* BRK */
    {0x50, "BVC", RELAT, 2, CYCLES_CROSS_PAGE_ADDS_ONE | CYCLES_BRANCH_TAKEN_ADDS_ONE}, /* BVC */
    {0x70, "BVS", RELAT, 2, CYCLES_CROSS_PAGE_ADDS_ONE | CYCLES_BRANCH_TAKEN_ADDS_ONE}, /* BVS */

    {0x18, "CLC", IMPLI, 2, 0}, /* CLC */

    {0xD8, "CLD", IMPLI, 2, 0}, /* CLD */

    {0x58, "CLI", IMPLI, 2, 0}, /* CLI */

    {0xB8, "CLV", IMPLI, 2, 0}, /* CLV */

    {0xC9, "CMP", IMMED, 2, 0}, /* CMP */
    {0xC5, "CMP", ZEROP, 3, 0},
    {0xD5, "CMP", ZEPIX, 4, 0},
    {0xCD, "CMP", ABSOL, 4, 0},
    {0xDD, "CMP", ABSIX, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0xD9, "CMP", ABSIY, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0xC1, "CMP", INDIN, 6, 0},
    {0xD1, "CMP", ININD, 5, CYCLES_CROSS_PAGE_ADDS_ONE},

    {0xE0, "CPX", IMMED, 2, 0}, /* CPX */
    {0xE4, "CPX", ZEROP, 3, 0},
    {0xEC, "CPX", ABSOL, 4, 0},

    {0xC0, "CPY", IMMED, 2, 0}, /* CPY */
    {0xC4, "CPY", ZEROP, 3, 0},
    {0xCC, "CPY", ABSOL, 4, 0},

    {0xC6, "DEC", ZEROP, 5, 0}, /* DEC */
    {0xD6, "DEC", ZEPIX, 6, 0},
    {0xCE, "DEC", ABSOL, 6, 0},
    {0xDE, "DEC", ABSIX, 7, 0},

    {0xCA, "DEX", IMPLI, 2, 0}, /* DEX */

    {0x88, "DEY", IMPLI, 2, 0}, /* DEY */

    {0x49, "EOR", IMMED, 2, 0}, /* EOR */
    {0x45, "EOR", ZEROP, 3, 0},
    {0x55, "EOR", ZEPIX, 4, 0},
    {0x4D, "EOR", ABSOL, 4, 0},
    {0x5D, "EOR", ABSIX, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0x59, "EOR", ABSIY, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0x41, "EOR", INDIN, 6, 1},
    {0x51, "EOR", ININD, 5, CYCLES_CROSS_PAGE_ADDS_ONE},

    {0xE6, "INC", ZEROP, 5, 0}, /* INC */
    {0xF6, "INC", ZEPIX, 6, 0},
    {0xEE, "INC", ABSOL, 6, 0},
    {0xFE, "INC", ABSIX, 7, 0},

    {0xE8, "INX", IMPLI, 2, 0}, /* INX */

    {0xC8, "INY", IMPLI, 2, 0}, /* INY */

    {0x4C, "JMP", ABSOL, 3, 0}, /* JMP */
    {0x6C, "JMP", INDIA, 5, 0},

    {0x20, "JSR", ABSOL, 6, 0}, /* JSR */

    {0xA9, "LDA", IMMED, 2, 0}, /* LDA */
    {0xA5, "LDA", ZEROP, 3, 0},
    {0xB5, "LDA", ZEPIX, 4, 0},
    {0xAD, "LDA", ABSOL, 4, 0},
    {0xBD, "LDA", ABSIX, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0xB9, "LDA", ABSIY, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0xA1, "LDA", INDIN, 6, 0},
    {0xB1, "LDA", ININD, 5, CYCLES_CROSS_PAGE_ADDS_ONE},

    {0xA2, "LDX", IMMED, 2, 0}, /* LDX */
    {0xA6, "LDX", ZEROP, 3, 0},
    {0xB6, "LDX", ZEPIY, 4, 0},
    {0xAE, "LDX", ABSOL, 4, 0},
    {0xBE, "LDX", ABSIY, 4, CYCLES_CROSS_PAGE_ADDS_ONE},

    {0xA0, "LDY", IMMED, 2, 0}, /* LDY */
    {0xA4, "LDY", ZEROP, 3, 0},
    {0xB4, "LDY", ZEPIX, 4, 0},
    {0xAC, "LDY", ABSOL, 4, 0},
    {0xBC, "LDY", ABSIX, 4, CYCLES_CROSS_PAGE_ADDS_ONE},

    {0x4A, "LSR", ACCUM, 2, 0}, /* LSR */
    {0x46, "LSR", ZEROP, 5, 0},
    {0x56, "LSR", ZEPIX, 6, 0},
    {0x4E, "LSR", ABSOL, 6, 0},
    {0x5E, "LSR", ABSIX, 7, 0},

    {0xEA, "NOP", IMPLI, 2, 0}, /* NOP */

    {0x09, "ORA", IMMED, 2, 0}, /* ORA */
    {0x05, "ORA", ZEROP, 3, 0},
    {0x15, "ORA", ZEPIX, 4, 0},
    {0x0D, "ORA", ABSOL, 4, 0},
    {0x1D, "ORA", ABSIX, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0x19, "ORA", ABSIY, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0x01, "ORA", INDIN, 6, 0},
    {0x11, "ORA", ININD, 5, CYCLES_CROSS_PAGE_ADDS_ONE},

    {0x48, "PHA", IMPLI, 3, 0}, /* PHA */

    {0x08, "PHP", IMPLI, 3, 0}, /* PHP */

    {0x68, "PLA", IMPLI, 4, 0}, /* PLA */

    {0x28, "PLP", IMPLI, 4, 0}, /* PLP */

    {0x2A, "ROL", ACCUM, 2, 0}, /* ROL */
    {0x26, "ROL", ZEROP, 5, 0},
    {0x36, "ROL", ZEPIX, 6, 0},
    {0x2E, "ROL", ABSOL, 6, 0},
    {0x3E, "ROL", ABSIX, 7, 0},

    {0x6A, "ROR", ACCUM, 2, 0}, /* ROR */
    {0x66, "ROR", ZEROP, 5, 0},
    {0x76, "ROR", ZEPIX, 6, 0},
    {0x6E, "ROR", ABSOL, 6, 0},
    {0x7E, "ROR", ABSIX, 7, 0},

    {0x40, "RTI", IMPLI, 6, 0}, /* RTI */

    {0x60, "RTS", IMPLI, 6, 0}, /* RTS */

    {0xE9, "SBC", IMMED, 2, 0}, /* SBC */
    {0xE5, "SBC", ZEROP, 3, 0},
    {0xF5, "SBC", ZEPIX, 4, 0},
    {0xED, "SBC", ABSOL, 4, 0},
    {0xFD, "SBC", ABSIX, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0xF9, "SBC", ABSIY, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0xE1, "SBC", INDIN, 6, 0},
    {0xF1, "SBC", ININD, 5, CYCLES_CROSS_PAGE_ADDS_ONE},

    {0x38, "SEC", IMPLI, 2, 0}, /* SEC */

    {0xF8, "SED", IMPLI, 2, 0}, /* SED */

    {0x78, "SEI", IMPLI, 2, 0}, /* SEI */

    {0x85, "STA", ZEROP, 3, 0}, /* STA */
    {0x95, "STA", ZEPIX, 4, 0},
    {0x8D, "STA", ABSOL, 4, 0},
    {0x9D, "STA", ABSIX, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0x99, "STA", ABSIY, 4, CYCLES_CROSS_PAGE_ADDS_ONE},
    {0x81, "STA", INDIN, 6, 0},
    {0x91, "STA", ININD, 5, CYCLES_CROSS_PAGE_ADDS_ONE},

    {0x86, "STX", ZEROP, 3, 0}, /* STX */
    {0x96, "STX", ZEPIY, 4, 0},
    {0x8E, "STX", ABSOL, 4, 0},

    {0x84, "STY", ZEROP, 3, 0}, /* STY */
    {0x94, "STY", ZEPIX, 4, 0},
    {0x8C, "STY", ABSOL, 4, 0},

    {0xAA, "TAX", IMPLI, 2, 0}, /* TAX */

    {0xA8, "TAY", IMPLI, 2, 0}, /* TAY */

    {0xBA, "TSX", IMPLI, 2, 0}, /* TSX */

    {0x8A, "TXA", IMPLI, 2, 0}, /* TXA */

    {0x9A, "TXS", IMPLI, 2, 0}, /* TXS */

    {0x98, "TYA", IMPLI, 2, 0} /* TYA */
};

uint16_t calculate_branch(uint16_t pc, uint8_t offset) {
    int8_t relative = (int8_t)offset;
    return pc + 1 + relative;
}
Array a;
void  disassemble_init() {
    initArray(&a);
}

void disassemble_exit() {
    freeArray(&a);
}

static uint8_t instruction_size(addressing_mode_e mode) {
    switch (mode) {
    case IMPLI:
    case ACCUM:
        return 1;

    case IMMED:
    case ZEROP:
    case ZEPIX:
    case ZEPIY:
    case INDIN:
    case ININD:
    case RELAT:
        return 2;

    case ABSOL:
    case ABSIX:
    case ABSIY:
    case INDIA:
        return 3;
    }

    return 0;
}

uint16_t labels_handler(uint8_t* buff, uint16_t pc) (
}

uint16_t dis_start(uint8_t* buff, uint16_t pc) {
    uint8_t  opcode = buff[pc];
    bool     found  = 0;
    int      opcode_indx;
    int      entry;
    uint8_t  val8;
    uint16_t val16;
    uint16_t label;
    opcode_t c_opcode;
    uint8_t  lsb;
    uint8_t  msb;

    /* loops all instructions type and finds the current one */
    for (opcode_indx = 0; opcode_indx < NUMBER_OPCODES; opcode_indx++) {

        if (g_opcode_table[opcode_indx].number == opcode) {
            found    = 1;
            entry    = opcode_indx;
            c_opcode = g_opcode_table[opcode_indx];
        }
    }

    uint16_t instruction_pc = pc;
    /* terminates early if nothing is found */
    // printf("debug: \n");
    if (!found) {
        printf("A certain byte: couldn't be found. Terminating early!\n");
        exit(1);
    }

    /* never shows 0x00 opcode */
    // if (c_opcode.number == 0x00) {
    //     printf("\n");
    // }
    size_t label_indx;
    for (label_indx = 0; label_indx < a.used; label_indx++) {
        // printf("pc: %d, array_val: %d\n", pc, a.array[label_indx]);
        if (a.array[label_indx] == pc) {
            printf("\n");
            printf("L%04X:\n", pc);
        }
    }

    /* addressing mode per instruction */
    switch (c_opcode.addressing) {

    /* immediate value */
    case IMMED:
        pc += 1;
        val8 = buff[pc];
        printf("%04X:   %02X %04X    %s   #$%02X\n", instruction_pc, c_opcode.number, val8,
               c_opcode.mnemonic, val8);
        break;

    /* abs value */
    case ABSOL:
        if (c_opcode.number == 0x4C || c_opcode.number == 0x20) {
            uint8_t lsb = buff[pc + 1];
            uint8_t msb = buff[pc + 2];

            val16 = ((uint16_t)msb << 8) | lsb;

            insertArray(&a, val16);

            printf("%04X:   %02X %02X %02X   %s    L%04X\n", instruction_pc, c_opcode.number, lsb,
                   msb, c_opcode.mnemonic, val16);
        } else {
            uint8_t lsb = buff[pc + 1];
            uint8_t msb = buff[pc + 2];

            val16 = ((uint16_t)msb << 8) | lsb;

            printf("%04X:   %02X %04X    %s   $%04X\n", instruction_pc, c_opcode.number, val16,
                   c_opcode.mnemonic, val16);
        }
        break;

    /* zero page */
    case ZEROP:
        pc += 1;
        val8 = buff[pc];
        printf("%04X:   %02X %04X    %s    $%02X\n", instruction_pc, c_opcode.number, val8,
               c_opcode.mnemonic, val8);
        break;
    /* implied */
    case IMPLI:
        printf("%04X:   %02X         %s         \n", instruction_pc, c_opcode.number,
               c_opcode.mnemonic);
        break;

    /* indirect addressing */
    case INDIA:
        uint8_t lsb = buff[pc + 1];
        uint8_t msb = buff[pc + 2];
        val16       = ((uint16_t)msb << 8) | lsb;
        insertArray(&a, val16);
        printf("%04X:   %02X %02X  %02X    %s    L%04X\n", instruction_pc, c_opcode.number, lsb,
               msb, c_opcode.mnemonic, val16);

    /* abs X */
    case ABSIX:
        pc += 1;
        lsb = buff[pc];
        pc += 1;
        msb   = buff[pc];
        val16 = (msb << 8) | lsb;
        printf("%04X:   %02X %04X    %s   $%02X,X\n", instruction_pc, c_opcode.number, val16,
               c_opcode.mnemonic, val16);
        break;

    /* abs Y */
    case ABSIY:
        pc += 1;
        lsb = buff[pc];
        pc += 1;
        msb   = buff[pc];
        val16 = (msb << 8) | lsb;
        printf("%04X:   %02X %04X    %s   $%02X,Y\n", instruction_pc, c_opcode.number, val16,
               c_opcode.mnemonic, val16);
        break;

    /* zero page index X */
    case ZEPIX:
        pc += 1;
        val8 = buff[pc];
        printf("%04X:   %02X %04X    %s   $%02X,X\n", instruction_pc, c_opcode.number, val8,
               c_opcode.mnemonic, val8);
        break;

    /* zero page index Y */
    case ZEPIY:
        pc += 1;
        val8 = buff[pc];
        printf("%04X:   %02X %04X    %s   $%02X,Y\n", instruction_pc, c_opcode.number, val8,
               c_opcode.mnemonic, val8);
        break;
    case INDIN:
        break;

    case ININD:
        break;

    /* relative jumps */
    case RELAT:
        pc += 1;
        val8 = buff[pc];

        uint16_t dest = calculate_branch(pc, val8);
        insertArray(&a, dest);
        printf("%04X:   %02X %04X    %s    %04X,\n", instruction_pc, c_opcode.number, val8,
               c_opcode.mnemonic, dest);
        break;

    /* accum to the A register */
    case ACCUM:
        printf("%04X:   %02X         %s    A\n", instruction_pc, c_opcode.number,
               c_opcode.mnemonic);
        break;
    default:
        printf("opcode not found\n");
        exit(1);
        break;
    }

    return instruction_pc + instruction_size(c_opcode.addressing);
}
