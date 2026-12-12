#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "disasm.h"

int main(int argc, char* argv[]) {
    /* display banner */
    printf("NES disassembler\n"
           "Copyright (C) 2026,2027 martin-montas\n"
           "\n"
           "Usage: disasm6502 [<filename>]\n"
           "These arguments are required.\n");

    printf("\n");
    printf(" ============================================= \n");
    if (argc < 2) {
        printf("Requires at least to argument to run.\n");
        return EXIT_FAILURE;
    }

    /* runs disassembler */
    run(argv[1]);
    return EXIT_SUCCESS;
}
