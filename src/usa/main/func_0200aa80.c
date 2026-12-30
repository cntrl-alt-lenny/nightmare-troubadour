#include <nitro/mi.h>
#include "../game/object3d.h"

extern Object3d *func_0200acc0(void);
extern void Copy32(const void *src, void *dst, u32 size);
extern Object3d *func_0200abd0(Object3d *object);
extern int func_0200a120(Object3d *o, u32 mode, int val, int flag);

Object3d *func_0200aa80(void *model, void *tracks, int mode) {
    Object3d *object = func_0200acc0();

    if (!object) {
        return 0;
    }
    if (!model) {
        return 0;
    }
    MI_CpuClear32(object, sizeof(*object));
    Copy32(model, object, 0x30);
    if (mode == 1) {
        Object3d *active = func_0200abd0(object);

        if (active && tracks) {
            active->textureTracks = tracks;
            active->textureTracksOn = mode;
            func_0200a120(active, 0, 0, 0);
            func_0200a120(active, 1, 0, 0);
        }
        return active;
    }
    return 0;
}
