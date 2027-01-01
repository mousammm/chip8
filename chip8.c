#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;

//
// caller free the return memeory
//
u8 *load_rom(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "Cant open %s\n", path);
        return NULL; 
    }

    fseek(f, 0, SEEK_END);
    size_t fsz = (size_t)ftell(f);
    rewind(f);

    unsigned char *buf = malloc(fsz);
    size_t bytes_read = fread(buf, 1, fsz, f);
    if (bytes_read != fsz) {
        fprintf(stderr, "Error reading %s\n", path);
        return NULL; 
    }

    fclose(f);
    return buf;
}

int main(int argc, char **argv)
{
    //
    // Only works when passed 2 argument
    // ./chip8 <rom_file>
    //
    if (argc < 2) {
        printf("Usage: %s <path/to/rom>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    u8 *rom = load_rom(argv[1]);

    exit(EXIT_SUCCESS);
}
