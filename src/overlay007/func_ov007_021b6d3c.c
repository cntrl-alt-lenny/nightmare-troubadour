#include "game/memory_clear.h"
#include "game/ov007_shared.h"

extern void *func_0202d7fc(int a, int b, int c, int d);

int func_ov007_021b6d3c(Ov007_021b8e90 *self) {
    MI_CpuClear32(&data_ov007_021b8e90, sizeof(data_ov007_021b8e90));
    self->state = 0;
    self->timer = 0;
    func_0202d7fc(4, 1, 0, -1);
    return 1;
}
