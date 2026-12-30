#include "game/memory_clear.h"
#include "game/ov000_core.h"

typedef unsigned char u8;
typedef unsigned int u32;

void func_ov000_021b6678(Ov000Button *button, u32 x, u32 y, int width, int height) {
    MI_CpuClear32(button, sizeof(*button));
    button->x = x;
    button->y = y;
    button->width = width;
    button->height = height;
    button->active = 1;
    button->shown = 1;
}
