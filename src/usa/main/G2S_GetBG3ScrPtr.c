#include "../game/scene2d.h"
typedef unsigned short u16;
typedef unsigned int u32;

unsigned short *G2S_GetBG3ScrPtr(void) {
    u32 mode = REG_DB_DISPCNT & 7;
    u16 v = REG_DB_BG3CNT;
    u32 sz = (u32)(v & 0x1f00) >> 8;
    switch (mode) {
    case 0:
    case 1:
    case 2:
        return (unsigned short *)((sz << 11) + SUB_BG_VRAM);
    case 3:
    case 4:
    case 5:
        if (v & 0x80) {
            return (unsigned short *)((sz << 14) + SUB_BG_VRAM);
        } else {
            return (unsigned short *)((sz << 11) + SUB_BG_VRAM);
        }
    case 6:
        return 0;
    default:
        return 0;
    }
}
