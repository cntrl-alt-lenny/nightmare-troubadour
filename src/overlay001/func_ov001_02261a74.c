#include "game/memory_clear.h"

extern void *Vram_GetSubBg1TileBase(void);

void func_ov001_02261a74(unsigned int flags) {
    if (flags & 8) {
        MI_CpuClear32((char *)Vram_GetSubBg1TileBase() + 0x820, 0x2800);
    }
}
