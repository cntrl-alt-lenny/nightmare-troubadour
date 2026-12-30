#include "game/memory_clear.h"
#include "game/ov000_shared.h"

/* Pointer addition reverses the operands of the tile address calculation. */
extern void *Layer_GetTiles(int layer);

void func_ov000_021c0edc(void) {
    Ov000_0225cf5c *story = &data_ov000_0225cf5c;
    int tiles = data_ov000_0225cf5c.unk124 ? story->unk124 : 0x4a0;

    MI_CpuClearFast((void *)(tiles + (int)Layer_GetTiles(8)), 0x1500);
}
