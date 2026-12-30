#include "../game/object3d.h"

int func_0200d4a8(Object3d *object, int index, int address) {
    int i;

    for (i = 0; i < 8; i++) {
        if (object->paletteOverrides[i].index < 0 || index == object->paletteOverrides[i].index) {
            break;
        }
    }
    if (i == 8) {
        return 0;
    }
    object->paletteOverrides[i].unk00.address = address;
    object->paletteOverrides[i].index = index;
    return 1;
}
