#include <nitro/mi.h>
#include "../game/object3d.h"

extern Object3d *func_0200ac8c(void);
extern Object3d *func_0200ab9c(Object3d *object);
extern void Copy32(const void *src, void *dst, unsigned int size);

Object3d *func_0200ab24(Model *model) {
    Object3d *object = func_0200ac8c();

    if (object == 0) {
        return 0;
    }
    if (model == 0) {
        return 0;
    }
    MI_CpuClear32(object, sizeof(*object));
    Copy32(model, object, sizeof(*model));
    return func_0200ab9c(object);
}
