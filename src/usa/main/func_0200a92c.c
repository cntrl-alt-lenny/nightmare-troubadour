#include "../game/object3d.h"

extern Object3d *func_0200a9a4(void *model, Object3d *parent);
extern Object3d *func_0200abd0(Object3d *object);
extern int func_0200a120(Object3d *object, unsigned int unk1, int unk2, int unk3);

Object3d *func_0200a92c(void *model, Object3d *parent, void *tracks, int mode) {
    Object3d *object = func_0200a9a4(model, parent);
    Object3d *active;

    if (object == 0) {
        return 0;
    }
    if (mode != 1) {
        return object;
    }
    active = func_0200abd0(object);
    if (active != 0 && tracks != 0) {
        active->textureTracks = tracks;
        active->textureTracksOn = mode;
        func_0200a120(active, 0, 0, 0);
        func_0200a120(active, 1, 0, 0);
    }
    return active;
}
