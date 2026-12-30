#include "game/memory_clear.h"
#include "game/ov003_shared.h"
#include "game/scene2d.h"

int func_ov003_021b8fb8(void *self) {
    u16 *sub = DB_BG_PALETTE(0);
    u16 *main = BG_PALETTE(0);

    MI_CpuClear32(&data_ov003_021bb378, 0x1c);
    *sub = 0;
    *main = *sub;
    return 1;
}
