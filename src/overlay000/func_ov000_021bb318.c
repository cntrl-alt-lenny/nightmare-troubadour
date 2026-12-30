#include "game/memory_clear.h"
#include "game/ov000_object.h"

typedef Ov000Object Unk021ba204;
typedef Ov000Texture Unk021b9034;

void func_ov000_021bb318(Ov000Object *obj, Ov000Texture *texture) {
    MI_CpuClear32(obj, sizeof(*obj));
    func_ov000_021ba204(obj, texture);
    obj->unkD2_2 = 1;
    obj->unkD0 = 0x10;
}
