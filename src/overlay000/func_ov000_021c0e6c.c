#include "game/memory_clear.h"
#include "game/ov000_shared.h"

extern u16 *Layer_GetMap(int layer);
/* Pointer addition reverses the operands of the tile address calculation. */
extern void *Layer_GetTiles(int layer);

void func_ov000_021c0e6c(void) {
    Ov000_0225cf5c *story = &data_ov000_0225cf5c;
    int offset = data_ov000_0225cf5c.unk128 ? story->unk128 + 0x840 : 0x20;

    MI_CpuClearFast(Layer_GetMap(3), 0x800);
    MI_CpuClearFast((void *)(offset + (int)Layer_GetTiles(3)), 0x1640);
}
