#include "game/memory_clear.h"
#include "game/ov000_shared.h"

extern void func_ov000_021c0f74(void);
extern void *Layer_GetTiles(int layer);
extern u16 *Layer_GetMap(int layer);

int func_ov000_021c111c(void)
{
    Ov000_0225cf5c *story = &data_ov000_0225cf5c;

    if (!story->unk130_16) {
        story->callback38();
    } else {
        func_ov000_021c0f74();
        MI_CpuClearFast(Layer_GetTiles(8), 0x20);
        MI_CpuClearFast(Layer_GetMap(8), 0x800);
    }
    story->unk130_16 = 1;
    return 1;
}
