#include "../game/scene2d.h"
#include <nitro/mi.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

void Text_InitArea(TextState *text, int width, int height) {
    MI_CpuClear32(text, sizeof(*text));
    text->width = (u16)width;
    text->height = (u16)height;
    text->delay = 255;
}
