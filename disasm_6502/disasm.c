#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "disasm.h"
#include "instructions.h"

void handleNES(uint8_t* buff, long file_len, FILE* src_file) {
    size_t   prgROM     = buff[4];
    size_t   chrROM     = buff[5];
    unsigned vrom8count = buff[5];
    unsigned ctrlbyte   = buff[6];

    /* Gets size of file */
    size_t   prgROMtotal  = prgROM * 16384;
    size_t   chrROMtotal  = chrROM * 8192;
    size_t   totalROM     = 16 + prgROMtotal + chrROMtotal;
    bool     skip_trainer = (ctrlbyte & 0x04);
    uint16_t pc           = 0;
    FILE*    chr_file;

    /* Write CHR data for later use */
    chr_file = fopen("chr.bin", "wb");
    if (chr_file == NULL) {
        perror("Failed to open CHR file");
        return;
    }

    if (fseek(src_file, 16 + prgROMtotal, SEEK_SET) != 0) {
        perror("Failed to seek to CHR data");
        fclose(chr_file);
        return;
    }
    unsigned char tmp_buff[4096];
    size_t        bytes_read;
    size_t        total_written = 0;

    while ((bytes_read = fread(tmp_buff, 1, sizeof(tmp_buff), src_file)) > 0) {
        size_t bytes_written = fwrite(tmp_buff, 1, bytes_read, chr_file);
        total_written += bytes_written;
        if (bytes_written != bytes_read) {
            perror("Failed to write CHR data");
            break;
        }
    }
    if (ferror(src_file)) {
        perror("Failed to read CHR data");
    }
    fclose(chr_file);
    if (skip_trainer) {
        pc += 512;
    }

    while (pc < prgROMtotal) {
        pc = label_handler(buff, pc);
    }

    while (pc < prgROMtotal) {
        pc = dis_start(buff, pc);
    }
}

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
        return;
    }
    size_t bytes_read = fread(buff, 1, (size_t)file_size, file);
    if (bytes_read != (size_t)file_size) {
        fprintf(stderr, "Error reading file\n");
        free(buff);
        fclose(file);
        return;
    }

    char c1 = buff[0];
    char c2 = buff[1];
    char c3 = buff[2];
    char c4 = buff[3];
    char c5 = buff[4];
    char c6 = buff[5];

    char* str;

    str[0] = c1;
    str[1] = c2;
    str[2] = c3;
    str[3] = c4;
    str[4] = c5;
    str[5] = c6;
    str[6] = '\0';

    /* Confims if its a nes file */
    if (strncmp(str, "NES\1A", 6)) {
        handleNES(buff, file_size, file);
        fclose(file);
    } else {
        printf("Couldn't process the argument. Not a NES file.\n");
        exit(1);
    }
    disassemble_exit();
    free(buff);
}
