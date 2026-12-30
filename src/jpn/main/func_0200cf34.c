#include "../game/object3d.h"

/* A negative index changes all bits at once. */
int func_0200cf34(Object3d *object, int bit, int enabled) {
    if (bit < 0) {
        object->unk7c = enabled ? (unsigned int)-1 : 0u;
    } else if (enabled) {
        object->unk7c = object->unk7c | (1u << bit);
    } else {
        object->unk7c = object->unk7c & ~(1u << bit);
    }
    return 1;
}
