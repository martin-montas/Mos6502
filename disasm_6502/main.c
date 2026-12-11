#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "disasm.h"

int main(int argc, char* argv[]) {

    if (argc < 3) {
        printf(
            "This program requires a binary file as argument and the starting memory address.\n");
        return 1;
    }

    /* runs disassembler */
    uint16_t pc = (uint16_t)strtoul(argv[2], NULL, 0);
    run(argv[1], pc);
    return EXIT_SUCCESS;
}
