#include <stdint.h>
#include <stdlib.h>
#include "./disasm.h"
#include "./instructions.h"

void run(const char* file_name, uint16_t pc) {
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

    // DEBUG:
    //     for (size_t i = 0; i < bytes_read; i++) {
    //     printf("%02X\n", buffer[i]);
    // }

    while (pc < bytes_read) {
        pc = disassemble(buffer, pc);
        pc += 1;
    }

    free(buffer);
}
