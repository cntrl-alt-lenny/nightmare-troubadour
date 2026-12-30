#include <nitro/mi.h>
#include "../game/object3d.h"

extern int func_0200efc4(Object3d *object);
extern void func_0200bc28(Object3d *object, int nodeIndex);
extern int func_0200ea64(Object3d *object);

Object3d *func_0200ab9c(Object3d *object) {
    int i;

    if (object->model.textures && !func_0200efc4(object)) {
        MI_CpuClear32(object, sizeof(*object));
        return 0;
    }
    object->used = 1;
    object->ready = 1;
    object->scaleX = 0x1000;
    object->scaleY = 0x1000;
    object->draw = func_0200bc28;
    object->free = func_0200ea64;
    object->freeArgument = object;
    for (i = 0; i < 8; i++) {
        object->textureOverrides[i].index = -1;
    }
    for (i = 0; i < 8; i++) {
        object->paletteOverrides[i].index = -1;
    }
    object->alphaScaleMask = -1;
    object->zeroAlphaMask = -1;
    object->unk7c = 0;
    return object;
}
