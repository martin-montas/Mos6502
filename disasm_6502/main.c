#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "disasm.h"

int main(int argc, char* argv[]) {
    printf("NES disassembler\n"
           "Copyright (C) 2026,2027 martin-montas\n"
           "\n"
           "Usage: disasm6502 [<filename>] [<byte_to_read_from>]\n"
           "These arguments are required.\n");

    printf("\n");
    printf(" ============================================= \n");
    if (argc < 3) {
        printf("Requires at least to argument to run.\n");
        return 1;
    }

    /* runs disassembler */
    uint16_t pc = (uint16_t)strtoul(argv[2], NULL, 0);
    run(argv[1], pc);
    return EXIT_SUCCESS;
}
