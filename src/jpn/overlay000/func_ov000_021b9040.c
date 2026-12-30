#include "../game/ov000_object.h"

extern u32 func_ov000_021b9514(Ov000Object *obj);
extern void func_ov000_021b7f6c(Ov000Object *obj);

int func_ov000_021b9040(Ov000Object *obj) {
    if (func_ov000_021b9514(obj)) {
        if (obj->unkB8) {
            obj->unkB8(obj);
        }
        func_ov000_021b7f6c(obj);
    }
    return 0;
}
