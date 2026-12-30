#include "../game/ov000_object.h"

extern void func_ov000_021b7f30(Ov000Object *obj);

void func_ov011_02280fc8(Ov000Object *objs)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        func_ov000_021b7f30(&objs[i]);
    }
}
