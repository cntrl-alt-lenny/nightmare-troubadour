#include <nitro/g2.h>
#include "../game/scene2d.h"

void *Vram_GetSubBg0TileBase(void) {
    return (void *)((((REG_DB_BG0CNT & BG_TILES(15)) >> 2) << 14) + SUB_BG_VRAM);
}
