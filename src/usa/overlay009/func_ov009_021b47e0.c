#include <nitro/mi.h>
#include "../game/ov009_shared.h"

int func_ov009_021b47e0(Ov009_021b6954 *arg0) {
    MI_CpuClear32(&data_ov009_021b48b4, sizeof(data_ov009_021b48b4));
    arg0->state = 0;
    arg0->timer = 0;
    return 1;
}
