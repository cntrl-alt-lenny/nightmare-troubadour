#include "game/memory_clear.h"
#include "game/object3d.h"

extern Object3d *func_0200ae48(void);
extern void Copy32(const void *src, void *dst, u32 size);
extern Object3d *func_0200ad58(Object3d *object);
extern int func_0200a2a8(Object3d *o, u32 mode, int val, int flag);

Object3d *func_0200ac08(void *model, void *tracks, int mode) {
    Object3d *object = func_0200ae48();

    if (!object) {
        return 0;
    }
    if (!model) {
        return 0;
    }
    MI_CpuClear32(object, sizeof(*object));
    Copy32(model, object, 0x30);
    if (mode == 1) {
        Object3d *active = func_0200ad58(object);

        if (active && tracks) {
            active->textureTracks = tracks;
            active->textureTracksOn = mode;
            func_0200a2a8(active, 0, 0, 0);
            func_0200a2a8(active, 1, 0, 0);
        }
        return active;
    }
    return 0;
}
