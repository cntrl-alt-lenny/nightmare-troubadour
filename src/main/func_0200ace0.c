#include <nitro/mi.h>
#include "game/object3d.h"

extern Object3d *func_0200ae48(void);
extern Object3d *func_0200ad58(Object3d *object);
extern void Copy32(const void *src, void *dst, unsigned int size);

Object3d *func_0200ace0(Model *model) {
    Object3d *object = func_0200ae48();

    if (object == 0) {
        return 0;
    }
    if (model == 0) {
        return 0;
    }
    MI_CpuClear32(object, sizeof(*object));
    Copy32(model, object, sizeof(*model));
    return func_0200ad58(object);
}
