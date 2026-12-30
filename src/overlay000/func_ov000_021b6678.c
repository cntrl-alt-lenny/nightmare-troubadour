#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 active : 1;
    u32 shown : 1;
    u32 unk0_2 : 5;
    u32 x : 9;
    u32 y : 9;
    u8 width;
    u8 height;
    u8 animation;
    u8 frame;
    u8 pad8[0xc];
} Ov000Button;

void func_ov000_021b6678(Ov000Button *button, u32 x, u32 y, int width, int height) {
    MI_CpuClear32(button, sizeof(*button));
    button->x = x;
    button->y = y;
    button->width = width;
    button->height = height;
    button->active = 1;
    button->shown = 1;
}
