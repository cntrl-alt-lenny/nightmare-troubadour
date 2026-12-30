#include "../game/ov000_object.h"

extern char *func_ov000_021b7c90(void *file, Ov000TextureArea *area);

int func_ov000_021b811c(Ov000Object *obj)
{
    if (obj->unkB4_0) {
        func_ov000_021b7c90(obj->unk54, &obj->unk94);
        obj->unkB4_0 = 0;
    }
    return 0;
}
