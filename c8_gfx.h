#ifndef c8_gfx_H
#define c8_gfx_H

#include "common.h"

typedef uint8_t  u8;
typedef uint32_t u32;

void c8_gfx_init(int scale, const char *title);
void c8_gfx_close(void);
bool c8_gfx_should_close(void);

void c8_gfx_begin_frame(void);
void c8_gfx_end_frame(void);
void c8_gfx_clear(u32 color);
void c8_gfx_draw_pixel(int x, int y, u32 color);

void c8_gfx_poll_input(u8 keys[16]);

uint64_t c8_gfx_ticks_ms(void);
void     c8_gfx_sleep_ms(uint32_t ms);

#endif
