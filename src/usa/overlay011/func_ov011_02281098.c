#include "../game/ov000_object.h"

extern int func_ov000_021b9140(Ov000Object *obj);

void func_ov011_02281098(Ov000Object *objs)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        func_ov000_021b9140(&objs[i]);
    }
}
