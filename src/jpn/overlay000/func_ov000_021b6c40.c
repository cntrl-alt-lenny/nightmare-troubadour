#include <nitro/mi.h>
#include "../game/ov000_shared.h"

void func_ov000_021b6c40(Ov000Unk *obj) {
    MI_CpuClear32(obj, sizeof(*obj));
    obj->unk8 = 0x1000;
}
