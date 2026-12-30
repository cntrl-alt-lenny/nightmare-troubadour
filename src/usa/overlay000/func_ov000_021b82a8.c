#include "../game/ov000_object.h"

void func_ov000_021b82a8(Ov000Object *obj, int x, int y)
{
    obj->unk64 = x + (obj->unk5c >> 1);
    obj->unk68 = y + (obj->unk60 >> 1);
}
