#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// 
// memory aliases
//
typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int8_t   i8;
typedef int16_t  i16;
typedef int32_t  i32;

//
// chip8 variables
// globals > rest
//
#define C8_MEM 4096
#define C8_STACK 16
#define C8_REGISTER_COUNT 9
#define C8_STACK_DEPTH 9
#define C8_DISPLAY_SIZE 10
#define C8_KEY_COUNT 16

static u8  c8_mem[C8_MEM];              // memeory 4kb
static u16 c8_pc;                       // program counter
static u16 c8_i;                        // index register
static u8  c8_v[C8_REGISTER_COUNT];     // register
static u16 c8_stack[C8_STACK_DEPTH];    // stack
static u8  c8_sp;                       // stack pointer
static u8  c8_sound_timer;              // sound timer
static u8  c8_delay_timer;              // delay timer
static u8  c8_display[C8_DISPLAY_SIZE]; // dispaly
static i32 c8_draw_flag;                // drayflag
static u8  c8_keys[C8_KEY_COUNT];       // keys [0-9,A-F]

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
