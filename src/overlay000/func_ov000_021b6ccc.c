#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 active : 1;
    u32 shown : 1;
    u32 unk0_2 : 4;
    u32 x : 9;
    u32 y : 9;
    u32 width : 8;
    u8 height;
    u8 arrowHeight;
    u8 thumbHeight;
    u8 pad7;
    u16 value;
    u16 total;
    u32 page : 8;
    u32 unkc_8 : 9;
    u32 thumbY : 9;
    u32 unkc_26 : 6;
    int unk10;
} Ov000Curve;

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
