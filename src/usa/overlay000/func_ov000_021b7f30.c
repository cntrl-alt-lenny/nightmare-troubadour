#include "../game/ov000_object.h"

extern void func_ov000_021b6f6c(void *);

void func_ov000_021b7f30(Ov000Object *obj)
{
    func_ov000_021b6f6c(obj->unk54);
    obj->unk58 = 0;
    obj->unkB4_1 = 0;
}
