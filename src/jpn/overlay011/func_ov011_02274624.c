#include "../game/ov000_object.h"

extern void func_ov000_021b7e30(Ov000Object *obj);

void func_ov011_02274624(Ov000Object *objs)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        func_ov000_021b7e30(&objs[i]);
    }
}
