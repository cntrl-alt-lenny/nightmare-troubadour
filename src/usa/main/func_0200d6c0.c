#include "../game/object3d.h"

int func_0200d6c0(Object3d *object, int index, int address, ModelTexture *texture) {
    int i;
    ModelTexture *entry;

    for (i = 0; i < OVERRIDE_COUNT; i++) {
        if (object->textureOverrides[i].index < 0 || index == object->textureOverrides[i].index) {
            break;
        }
    }
    if (i == OVERRIDE_COUNT) {
        return 0;
    }
    entry = &object->textureOverrides[i].texture;
    *entry = *texture;
    entry->address = address;
    object->textureOverrides[i].index = index;
    return 1;
}
