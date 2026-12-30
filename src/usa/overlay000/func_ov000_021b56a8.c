#include "../game/ov000_core.h"

typedef unsigned short u16;

void func_ov000_021b56a8(Ov000Menu *obj) {
    int index = obj->unk18_29;

    obj->unk34[index] = obj->unk2c;
    obj->unk18_29 = (index + 1) % 8;
}
