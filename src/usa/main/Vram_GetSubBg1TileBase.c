#include <nitro/g2.h>
#include "../game/scene2d.h"

void *Vram_GetSubBg1TileBase(void) {
    return (void *)((((REG_DB_BG1CNT & BG_TILES(15)) >> 2) << 14) + SUB_BG_VRAM);
}
