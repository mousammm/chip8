#include <raylib.h>

//
// Standard hex keypad layout:
//   1 2 3 C
//   4 5 6 D
//   7 8 9 E
//   A 0 B F
//
static const int keymap[16] = {
    KEY_X,     KEY_ONE,   KEY_TWO,   KEY_THREE,  // 0 1 2 3
    KEY_Q,     KEY_W,     KEY_E,     KEY_A,      // 4 5 6 7
    KEY_S,     KEY_D,     KEY_Z,     KEY_C,      // 8 9 A B
    KEY_FOUR,  KEY_R,     KEY_F,     KEY_V       // C D E F
};

void c8_gfx_init(int scale, const char *title)
{
    InitWindow(C8_DISPLAY_WIDTH*scale, C8_DISPLAY_HEIGHT*scale, title);
}

void c8_gfx_close(void)
{
    CloseWindow();
}

bool c8_gfx_should_close(void)
{
    return (b32)WindowShouldClose();
}

void c8_gfx_begin_frame(void)
{
    BeginDrawing();
}

void c8_gfx_end_frame(void)
{
    EndDrawing();
}

static Color u32_to_color(u32 c)
{
    Color col = { (u8)((c >> 24) & 0xFF),
                  (u8)((c >> 16) & 0xFF),
                  (u8)((c >>  8) & 0xFF),
                  (u8)( c        & 0xFF) };
    return col;
}

void c8_gfx_clear(u32 color)
{
    ClearBackground(u32_to_color(color));
}

void c8_gfx_draw_pixel(int x, int y, u32 color)
{
    int scale = GetScreenWidth() / C8_DISPLAY_WIDTH;
    DrawRectangle(x * scale, y * scale, scale, scale, u32_to_color(color));
}

void c8_gfx_poll_input(u8 keys[16])
{
    for (int i = 0; i < 16; i++)
        keys[i] = IsKeyDown(keymap[i]) ? 1 : 0;
}

//
// monotonic clock in seconds
//
double c8_now_sec(void)
{
    return GetTime();
}

//
// wait until target_sec seconds have elapsed since frame_start
//
void c8_pace_frame(double frame_start, double target_sec)
{
    double deadline = frame_start + target_sec;

    for (;;) {
        double now = c8_now_sec();
        double remaining = deadline - now;

        if (remaining <= 0.0) break;

        if (remaining > 0.002) {
            WaitTime(remaining - 0.001);
        } else {
            // busy-spin the last ~2 ms for precise timing
        }
    }
}
