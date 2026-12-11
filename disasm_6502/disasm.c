uint8_t* parse_file(const char* file_name) {
    FILE* file = fopen(file_name, "rb");

    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    if (file_size < 0) {
        perror("ftell");
        fclose(file);
        return 1;
    }
    uint8_t* buffer = malloc((size_t)file_size);
    if (buffer == NULL && file_size > 0) {
        perror("malloc");
        fclose(file);
        return 1;
    }
    size_t bytes_read = fread(buffer, 1, (size_t)file_size, file);
    if (bytes_read != (size_t)file_size) {
        fprintf(stderr, "Error reading file\n");
        free(buffer);
        fclose(file);
        return 1;
    }
    fclose(file);

    // for (size_t i = 0; i < bytes_read; i++)
    // {
    //     printf("%02X\n", buffer[i]);
    // }
    run(buffer, file_size);
    free(buffer);
}

void run(uint8_t* buffer, long file_size) {
    // foobar
}
