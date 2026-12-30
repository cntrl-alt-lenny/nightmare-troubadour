#include "game/memory_clear.h"
#include "game/ov003_shared.h"

int func_ov003_021b8fb8(void *self) {
    u16 *sub = (u16 *)0x05000400;
    u16 *main = (u16 *)0x05000000;

    MI_CpuClear32(&data_ov003_021bb378, 0x1c);
    *sub = 0;
    *main = *sub;
    return 1;
}
