#include "../game/ov000_object.h"

extern int func_ov000_021b9040(Ov000Object *obj);

void func_ov011_02274720(Ov000Object *objs)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        func_ov000_021b9040(&objs[i]);
    }
}
