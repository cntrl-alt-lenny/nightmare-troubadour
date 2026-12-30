#include "../game/scene2d.h"
typedef unsigned short u16;
typedef unsigned int u32;

static inline u32 GetCharOffset(void) {
    return (REG_DISPCNT & 0x07000000) >> 24;
}

void *G2_GetBG1CharPtr(void) {
    int cnt = REG_BG1CNT;
    return (void *)(BG_VRAM + GetCharOffset() * 0x10000 + ((cnt & 0x3c) >> 2) * 0x4000);
}
