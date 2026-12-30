#include "../game/shared_scene.h"
#include "../game/object3d.h"

int func_0200d654(Object3d *object, int index, u32 address, int mode) {
    u32 current = object->model.textures[index].address;

    if (current == address) {
        return 1;
    }
    if (mode == 1) {
        if (current < address) {
            return 1;
        }
    } else if (mode == 2) {
        if (current > address) {
            return 1;
        }
    }
    object->textureMove.address = address;
    object->textureMove.index = index;
    object->textureMovePending = 1;
    gSharedState.vramMovesPending = 1;
    return 1;
}
