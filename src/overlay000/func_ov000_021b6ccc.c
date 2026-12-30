#include "game/memory_clear.h"
#include "game/ov000_curve.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

void func_ov000_021b6ccc(Ov000Curve *bar, int x, int y, int width, int height, int arrowHeight,
    int thumbHeight, int total, int page) {
    MI_CpuClear32(bar, sizeof(*bar));
    bar->x = x;
    bar->y = y;
    bar->width = width;
    bar->height = height;
    bar->arrowHeight = arrowHeight;
    bar->thumbHeight = thumbHeight;
    bar->total = total;
    bar->page = page;
    bar->thumbY = y + arrowHeight;
    bar->active = 1;
    bar->shown = 1;
}
