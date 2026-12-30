#include "../game/scene2d.h"
typedef unsigned short u16;
typedef unsigned int u32;

void *G2S_GetBG2CharPtr(void) {
    int mode = REG_DB_DISPCNT & 7;
    u16 v = REG_DB_BG2CNT;
    if (mode < 5 || !(v & 0x80)) {
        return (void *)(((((u32)(v & 0x3c)) >> 2) << 14) + SUB_BG_VRAM);
    }
    return 0;
}
