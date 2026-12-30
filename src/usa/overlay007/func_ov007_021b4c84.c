#include <nitro/mi.h>
#include "../game/ov007_shared.h"

extern void *func_0202d1fc(int a, int b, int c, int d);

int func_ov007_021b4c84(Ov007_021b8e90 *self) {
    MI_CpuClear32(&data_ov007_021b6db0, sizeof(data_ov007_021b6db0));
    self->state = 0;
    self->timer = 0;
    func_0202d1fc(4, 1, 0, -1);
    return 1;
}
