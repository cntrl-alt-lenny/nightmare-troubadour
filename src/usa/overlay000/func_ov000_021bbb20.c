#include <nitro/mi.h>
#include "../game/ov000_object.h"

extern void *func_02026f30(int id);

void func_ov000_021bbb20(void) {
    void *file = func_02026f30(0);

    MI_CpuClear32(&data_ov000_022718b0, sizeof(data_ov000_022718b0));
    data_ov000_022718b0.unk0 = func_ov000_021b75a4(0, file);
}
