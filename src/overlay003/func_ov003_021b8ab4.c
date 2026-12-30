#include "game/memory_clear.h"
#include "game/ov003_shared.h"

int func_ov003_021b8ab4(Ov003ScrollBar *bar) {
    MI_CpuClear32(&data_ov003_021bb310, sizeof(Ov003ScrollBar));
    return 1;
}
