#include <stdint.h>
#include <stdlib.h>
#include "disasm.h"
#include "instructions.h"

// void confirm_nes(uint8_t* buffer, ) {
//
// }

void run(const char* file_name) {
    FILE* file = fopen(file_name, "rb");

    if (file == NULL) {
        perror("fopen");
        return;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    if (file_size < 0) {
        perror("ftell");
        fclose(file);
        return;
    }
    uint8_t* buffer = malloc((size_t)file_size);
    if (buffer == NULL && file_size > 0) {
        perror("malloc");
        fclose(file);
        return;
    }
    size_t bytes_read = fread(buffer, 1, (size_t)file_size, file);
    if (bytes_read != (size_t)file_size) {
        fprintf(stderr, "Error reading file\n");
        free(buffer);
        fclose(file);
        return;
    }
    fclose(file);

    uint16_t pc = 0;

    while (pc < bytes_read) {
        pc = disassemble(buffer, pc);
    }

    disassemble_exit();
    free(buffer);
}
