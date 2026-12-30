#include "game/ov000_object.h"

extern char *func_ov000_021b9d3c(void *file, Ov000TextureArea *area);

int func_ov000_021ba1c8(Ov000Object *obj)
{
    if (obj->unkB4_0) {
        func_ov000_021b9d3c(obj->unk54, &obj->unk94);
        obj->unkB4_0 = 0;
    }
    return 0;
}
