#include <stdio.h>
#include "disasm.h"

int int main(int argc, char* argv[]) {

    if (argc < 2) {
        printf("This program requires a binary file as argument.\n");
        exit(1);
    }

    /* runs disassembler */
    run(argv[1]);
    return EXIT_SUCCESS;
}
