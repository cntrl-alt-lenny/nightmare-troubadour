#include "game/memory_clear.h"

extern void *Vram_GetSubBg1TileBase(void);
extern int G2_GetBG1CharPtr(void);

void func_ov017_0225fc2c(int flags)
{
    if (flags & 1) {
        MI_CpuClearFast((char *)Vram_GetSubBg1TileBase() + 0x20, 0x600);
    }
    if (flags & 2) {
        MI_CpuClearFast((char *)Vram_GetSubBg1TileBase() + 0x620, 0x3600);
    }
    if (flags & 4) {
        MI_CpuClearFast((char *)G2_GetBG1CharPtr() + 0x3c20, 0xa00);
    }
    if (flags & 8) {
        MI_CpuClearFast((char *)G2_GetBG1CharPtr() + 0x4620, 0x3200);
    }
}
