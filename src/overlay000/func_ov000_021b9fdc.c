#include "game/ov000_object.h"

extern void func_ov000_021b9018(void *);

void func_ov000_021b9fdc(Ov000Object *obj)
{
    func_ov000_021b9018(obj->unk54);
    obj->unk58 = 0;
    obj->unkB4_1 = 0;
}
