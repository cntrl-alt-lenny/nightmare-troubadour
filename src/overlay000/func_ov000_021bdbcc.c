#include "game/memory_clear.h"
#include "game/ov000_object.h"

extern void *func_020270d8(int id);

void func_ov000_021bdbcc(void) {
    void *file = func_020270d8(0);

    MI_CpuClear32(&data_ov000_0225a850, sizeof(data_ov000_0225a850));
    data_ov000_0225a850.unk0 = func_ov000_021b9650(0, file);
}
