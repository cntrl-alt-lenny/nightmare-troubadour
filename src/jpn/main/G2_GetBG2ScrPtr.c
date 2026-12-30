#include "../game/scene2d.h"
typedef unsigned short u16;
typedef unsigned int u32;

unsigned short *G2_GetBG2ScrPtr(void) {
    u32 mode = REG_DISPCNT & 7;
    u16 v = REG_BG2CNT;
    int base = ((REG_DISPCNT & 0x38000000) >> 27) << 16;
    u32 sz = (u32)(v & 0x1f00) >> 8;
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return (unsigned short *)(base + BG_VRAM + (sz << 11));
    case 5:
        if (v & 0x80) {
            return (unsigned short *)((sz << 14) + BG_VRAM);
        } else {
            return (unsigned short *)(base + BG_VRAM + (sz << 11));
        }
    case 6:
        return (unsigned short *)(BG_VRAM);
    default:
        return 0;
    }
}
