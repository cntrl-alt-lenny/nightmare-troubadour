#include <nitro/mi.h>
#include "../game/ov003_shared.h"

int func_ov003_021b6a14(Ov003ScrollBar *bar) {
    MI_CpuClear32(&data_ov003_021b9270, sizeof(Ov003ScrollBar));
    return 1;
}
