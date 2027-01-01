#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// 
// memory aliases
//
typedef int8_t   i8;
typedef int16_t  i16;
typedef int32_t  i32;

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;

typedef i8       b8;
typedef i32      b32;

//
// chip8 variables
// globals > rest
//
#define C8_MEM_SIZE         4096
#define C8_REGISTER_COUNT   16
#define C8_STACK_DEPTH      16
#define C8_KEY_COUNT        16
#define C8_DISPLAY_WIDTH    64
#define C8_DISPLAY_HEIGHT   32
#define C8_DISPLAY_SIZE     (C8_DISPLAY_WIDTH*C8_DISPLAY_HEIGHT)

static u8  c8_mem[C8_MEM_SIZE];         // 4kb or memory too high for my liking
static u8  c8_v[C8_REGISTER_COUNT];     // 16 general purpose register
static u16 c8_i;                        // index register
static u16 c8_pc;                       // program counter
static u16 c8_stack[C8_STACK_DEPTH];    // stack of depth size 16 (for func call and return val)
static u8  c8_sp;                       // stack pointer
static u8  c8_st;                       // sound timer
static u8  c8_dt;                       // delay timer
static u8  c8_display[C8_DISPLAY_SIZE]; // dispaly
static b32 c8_draw_flag;                // draw flag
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
