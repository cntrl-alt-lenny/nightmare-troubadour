#include "game/memory_clear.h"

typedef unsigned int u32;

typedef struct Model {
    unsigned char pad0[0x30];
} Model;

typedef struct Object3d {
    Model model;
    unsigned char pad30[0x38];
    u32 used : 1;
    unsigned char pad6c[0xcfc];
} Object3d;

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
    MI_CpuFill32(object, (const u32)0, sizeof(*object));
    Copy32(model, object, sizeof(*model));
    return func_0200ad58(object);
}
