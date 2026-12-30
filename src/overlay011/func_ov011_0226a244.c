#include "game/ov000_object.h"

extern int func_ov000_021bb1ec(Ov000Object *obj);

void func_ov011_0226a244(Ov000Object *objs)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        func_ov000_021bb1ec(&objs[i]);
    }
}
