#include <nitro/mi.h>
#include "../game/ov000_object.h"

typedef Ov000Object Unk021ba204;
typedef Ov000Texture Unk021b9034;

void func_ov000_021b926c(Ov000Object *obj, Ov000Texture *texture) {
    MI_CpuClear32(obj, sizeof(*obj));
    func_ov000_021b8158(obj, texture);
    obj->unkD2_2 = 1;
    obj->unkD0 = 0x10;
}
