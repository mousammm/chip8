#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "common.h"

//
// chip8 state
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

void c8_cycle();

//
// renderer
//
#include "c8_gfx.h"
#include "./c8_gfx_backend/c8_gfx_raylib.c"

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
    // 0xC000 RND uses rand() so we seed here
    //
    srand((unsigned)time(NULL));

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

    //
    // initialize and create the window
    //
    c8_gfx_init(15, "chip8 - emulator");

    //
    // 16.666... ms
    //
    const double FRAME_TIME = 1.0 / 60.0;

    //
    // for now we cycle first 100 inst
    //
    while (!c8_gfx_should_close()) {

        double frame_start = c8_now_sec();
        
        //
        // poll events
        //
        c8_gfx_poll_input(c8_keys);

        //
        // ~10 inst per 60hz i.e 600 inst
        //
        for (int i = 0; i < 10; ++i) c8_cycle();

        //
        // decrement once per frame (60 Hz)
        //
        if (c8_dt > 0) c8_dt--;
        if (c8_st > 0) c8_st--;

        //
        // render (only when display changed)
        //
        c8_gfx_begin_frame();
        if (c8_draw_flag) {
            c8_gfx_clear(0xFF0000FF);
            for (int y = 0; y < C8_DISPLAY_HEIGHT; y++) {
                for (int x = 0; x < C8_DISPLAY_WIDTH; x++) {
                    if (c8_display[y * C8_DISPLAY_WIDTH + x])
                        c8_gfx_draw_pixel(x, y, 0xFFFFFFFF);
                }
            }

            c8_draw_flag = false;
        }
        c8_gfx_end_frame();

        // Frame pacing
        // 1 60hz frame => 16.67ms
        // if this frame finished too early before hiting 16.67ms then this fun sleeps
        // so the next iteration starts exactly ~16.67ms after this one
        // keeping a constant 60fps
        // which make 10instructions/frame => a stable 600 instructions/sec
        c8_pace_frame(frame_start, FRAME_TIME);
    }

    c8_gfx_close();
    exit(EXIT_SUCCESS);
}

void c8_cycle(void)
{
    //
    // Fetch opcode i.e opcode => ABCD each 4bit
    //
    u16 opcode = (c8_mem[c8_pc] << 8) | (c8_mem[c8_pc+1]);
    c8_pc += 2;

    u8  x   = (opcode & 0x0F00) >> 8;  // -B--
    u8  y   = (opcode & 0x00F0) >> 4;  // --C-
    u8  n   = (opcode & 0x000F);       // ---D
    u8  nn  = (opcode & 0x00FF);       // --CD
    u16 nnn = (opcode & 0x0FFF);       // -BCD

    //
    // decode and execute
    //
    switch (opcode & 0xF000) {
        case 0x0000:
            switch (opcode) {
                case 0x00E0: // clear the screen
                    memset(c8_display, 0, C8_DISPLAY_SIZE);
                    c8_draw_flag = true;
                    break;
                
                case 0x00EE: // return from subroutine
                    c8_pc = c8_stack[--c8_sp];
                    break;

                default:     // 0NNN => Sys Addr ignored
                    break;
                } 
            break;

        case 0x1000: c8_pc = nnn;  break; /* JP to address */
        case 0x2000: c8_stack[c8_sp++] = c8_pc; c8_pc = nnn; break; /* CALL subroutines */ 
        case 0x3000: if (c8_v[x] == nn) c8_pc += 2; break;
        case 0x4000: if (c8_v[x] != nn) c8_pc += 2; break;
        case 0x5000: if (c8_v[x] == c8_v[y]) c8_pc += 2; break;
        case 0x6000: c8_v[x]  = nn; break;
        case 0x7000: c8_v[x] += nn; break;

        case 0x8000: // alu
            switch (opcode & 0x000F) {

                case 0x0000: c8_v[x]  = c8_v[y]; break;
                case 0x0001: c8_v[x] |= c8_v[y]; break;
                case 0x0002: c8_v[x] &= c8_v[y]; break;
                case 0x0003: c8_v[x] ^= c8_v[y]; break;

                case 0x0004: // add
                    {
                        u16 s = c8_v[x] + c8_v[y];
                        c8_v[0xF] = (s > 0xFF);
                        c8_v[x] = (u8)s;
                    }
                    break;

                case 0x0005: // sub
                    {
                        u16 d = c8_v[x] - c8_v[y];
                        c8_v[0xF] = (c8_v[x] >= c8_v[y]);
                        c8_v[x] = (u8)d;
                    }
                    break;

                case 0x0006: // shr
                    {
                        c8_v[0xF] = c8_v[x] & 0x1;
                        c8_v[x] >>= 1;
                    }
                    break;

                case 0x0007: // subn
                    {
                        u16 d = c8_v[y] - c8_v[x];
                        c8_v[0xF] = (c8_v[y] >= c8_v[x]);
                        c8_v[x] = (u8)d;
                    }
                    break;

                case 0x000E: // shl
                    {
                        c8_v[0xF] = (c8_v[x] >> 7) & 0x1;
                        c8_v[x] <<= 1;
                    }
                    break;
            }
            break;

        case 0x9000: if (c8_v[x] != c8_v[y]) c8_pc += 2; break;
        case 0xA000: c8_i = nnn; break;
        case 0xB000: c8_pc = nnn + c8_v[0]; break;
        case 0xC000: c8_v[x] = (rand() & 0xFF) & nn; break;

        case 0xD000: { // draw into window
                u8 vx = c8_v[x] % C8_DISPLAY_WIDTH;
                u8 vy = c8_v[y] % C8_DISPLAY_HEIGHT;
                c8_v[0xF] = 0;
                for (u8 row = 0; row < n; row++) {
                    u8 sprite = c8_mem[c8_i + row];
                    for (u8 col = 0; col < 8; col++) {
                        if (sprite & (0x80 >> col)) {
                            u16 px = vx + col;
                            u16 py = vy + row;
                            if (px < C8_DISPLAY_WIDTH && py < C8_DISPLAY_HEIGHT) {
                                u32 idx = (u32)py * C8_DISPLAY_WIDTH + px;
                                if (c8_display[idx]) c8_v[0xF] = 1;   // collision
                                c8_display[idx] ^= 1;
                            }
                        }
                    }
                }
                c8_draw_flag = true;
            }
            break;

        case 0xE000:
            switch (nn) {
                case 0x9E: if (c8_keys[c8_v[x]])  c8_pc += 2; break;  // SKP
                case 0xA1: if (!c8_keys[c8_v[x]]) c8_pc += 2; break;  // SKNP
                default:
                    fprintf(stderr, "Invalid key op EX%02X\n", nn);
            }
            break;

        case 0xF000:
            switch (opcode & 0x00FF) {
                case 0x0007: c8_v[x] = c8_dt; break;

                case 0x000A: // wait for a key press
                    {
                        bool got = false;
                        for (u8 k = 0; k < C8_KEY_COUNT; k++) {
                            if (c8_keys[k]) { c8_v[x] = k; got = true; break; }
                        }
                        if (!got) c8_pc -= 2;   // nothing pressed => try again next cycle
                    }
                    break;

                case 0x0015: c8_dt = c8_v[x]; break;
                case 0x0018: c8_st = c8_v[x]; break;
                case 0x001E: c8_i += c8_v[x]; break;

                case 0x0029: c8_i = C8_FONT_ADDR + c8_v[x] * 5; break;

                case 0x0033: // bcd
                    {
                        u8 val = c8_v[x];
                        c8_mem[c8_i] = val/100;
                        c8_mem[c8_i + 1] = (val / 10) % 10;
                        c8_mem[c8_i + 2] = val % 10;
                    }
                    break;

                case 0x0055:
                    for (u8 k = 0; k <= x; k++) c8_mem[c8_i + k] = c8_v[k];
                    c8_i += x + 1; // legacy fallback
                    break;

                case 0x0065:
                    for (u8 k = 0; k <= x; k++) c8_v[k] = c8_mem[c8_i + k];
                    c8_i += x + 1; // legacy fallback
                    break;
            }
            break;

        default:
            printf("Unknown opcode\n");
    }
}
