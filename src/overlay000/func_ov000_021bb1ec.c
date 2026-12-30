#include "game/ov000_object.h"

extern u32 func_ov000_021bb6c0(Ov000Object *obj);
extern void func_ov000_021ba118(Ov000Object *obj);

int func_ov000_021bb1ec(Ov000Object *obj) {
    if (func_ov000_021bb6c0(obj)) {
        if (obj->unkB8) {
            obj->unkB8(obj);
        }
        func_ov000_021ba118(obj);
    }
    return 0;
}
