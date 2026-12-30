#include <nitro/g2.h>
#include "game/memory_clear.h"
#include "game/scene2d.h"

typedef unsigned int u32;

void func_ov015_02268c5c(int flags) {
    if (flags & 2) {
        MI_CpuClear32((char *)Vram_GetSubBg0TileBase() + 0x20, 0xd00);
    }
    if (flags & 4) {
        MI_CpuClear32((char *)G2_GetBG1CharPtr() + 0x20, 0x1b80);
    }
    if (flags & 8) {
        MI_CpuClear32((char *)G2_GetBG1CharPtr() + 0x1ba0, 0x1e00);
    }
    REG_BG1OFS = 0x1fe0000;
}
