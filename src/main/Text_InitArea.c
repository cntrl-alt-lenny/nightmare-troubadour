#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 width;
    u32 height;
    char pad8[0x14];
    u8 delay;
    char pad1d[0x17];
} TextState;

void Text_InitArea(TextState *text, int width, int height) {
    MI_CpuClear32(text, sizeof(*text));
    text->width = (u16)width;
    text->height = (u16)height;
    text->delay = 255;
}
