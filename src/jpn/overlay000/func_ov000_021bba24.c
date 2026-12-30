#include <nitro/mi.h>
#include "../game/ov000_object.h"

extern void *func_02026ee8(int id);

void func_ov000_021bba24(void) {
    void *file = func_02026ee8(0);

    MI_CpuClear32(&data_ov000_0226f6d0, sizeof(data_ov000_0226f6d0));
    data_ov000_0226f6d0.unk0 = func_ov000_021b74a4(0, file);
}
