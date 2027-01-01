#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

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
// font data
//
#define C8_FONT_ADDR 0x050

static const u8 c8_font[80] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

//
// load the rom direclty into c8_mem[0x200]
// yeah the 1st 512 bytes is reserved for the interperter which idk
//
b32 c8_load_rom(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "Can't open %s\n", path);
        return false; 
    }

    fseek(f, 0, SEEK_END);
    long fsz = ftell(f);
    if (fsz < 0 || fsz > (C8_MEM_SIZE - 512)) {
        fprintf(stderr, "Rom file is too big.\n");
        fclose(f);
        return false; 
    }
    rewind(f);

    size_t n = fread(&c8_mem[0x200], 1, (size_t)fsz, f);
    fclose(f);

    if (n != (size_t)fsz) {
        fprintf(stderr, "Error reading %s\n", path);
        return false; 
    }

    return true;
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

    //
    // init chip8 states
    // if it was a struct we could 
    // something like this Chip8 c8 = {0};
    //
    memset(c8_mem,      0, sizeof(c8_mem));
    memset(c8_v,        0, sizeof(c8_v));
    memset(c8_stack,    0, sizeof(c8_stack));
    memset(c8_display,  0, sizeof(c8_display));
    memset(c8_keys,     0, sizeof(c8_keys));
    c8_i = c8_pc = c8_sp = c8_st = c8_dt = 0;
    c8_draw_flag = false;

    //
    // why ? cause we are loading the lom at address 0x200
    // program counter job is to points to the current inst
    //
    c8_pc = 0x200;

    //
    // load the font into c8_mem[0x050] 
    // idk why we need to load at specifically 0x050 it's what it is
    // UPDATE: cause the roms assuming font is loaded at 0x050
    //
    memcpy(&c8_mem[C8_FONT_ADDR], c8_font, sizeof(c8_font));

    //
    // yay loading the rom file
    //
    if(!c8_load_rom(argv[1])) exit(EXIT_FAILURE);

    exit(EXIT_SUCCESS);
}
