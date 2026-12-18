#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "disasm.h"
#include "instructions.h"

uint8_t* buff;
void     run(const char* file_name) {
    FILE* file = fopen(file_name, "r+b");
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
    buff = malloc((size_t)file_size);
    if (buff == NULL && file_size > 0) {
        perror("malloc");
        fclose(file);
        return;
    }
    size_t bytes_read = fread(buff, 1, (size_t)file_size, file);
    if (bytes_read != (size_t)file_size) {
        fprintf(stderr, "Error reading file\n");
        free(buff);
        fclose(file);
        return;
    }
    fclose(file);

    /* Confims if its an nes file */
    if (strncmp(buff, "NES\1A", 4)) {
        handle_NES(buff, file_size);
    } else {
        printf("Couldn't process the argument. Not a NES file.\n");
        exit(1);
    }
    disassemble_exit();
    free(buff);
}
