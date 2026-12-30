#include "../game/scene2d.h"
typedef unsigned short u16;
typedef unsigned int u32;

void *G2_GetBG0CharPtr(void) {
    int screen = (REG_BG0CNT & 0x3c) >> 2;
    int base = ((REG_DISPCNT & 0x07000000) >> 24) << 16;
    return (void *)(BG_VRAM + base + (screen << 14));
}
