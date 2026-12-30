#include "../game/ov000_object.h"

void func_ov000_021b9138(Ov000Object *obj, void (*callback)(Ov000Object *)) {
    obj->unkB8 = callback;
}
