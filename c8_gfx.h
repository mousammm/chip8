#ifndef c8_gfx_H
#define c8_gfx_H

#include "common.h"

void c8_gfx_init(int scale, const char *title);
void c8_gfx_close(void);
bool c8_gfx_should_close(void);

void c8_gfx_begin_frame(void);
void c8_gfx_end_frame(void);
void c8_gfx_clear(u32 color);
void c8_gfx_draw_pixel(int x, int y, u32 color);

void c8_gfx_poll_input(u8 keys[16]);

// return time in sec
double c8_now_sec(void);
// pase time until target_sec have elapsed since frame_start
void c8_pace_frame(double frame_start, double target_sec);

#endif
