#include "game/main_shared.h"
#include "game/memory_clear.h"
#include "game/object3d.h"
#include "game/ov000_object.h"

extern Object3d *func_0200ae48(void);
extern void Copy32(const void *src, void *dst, u32 size);
extern Object3d *func_0200ad58(Object3d *object);
extern void func_02007320(Ov000TextureNode *p);
extern void NNS_FndFreeToExpHeap(char *o, void *p);

Object3d *func_0200ab2c(void *model, Object3d *parent) {
    Object3d *object = func_0200ae48();

    if (!object) {
        return 0;
    }
    if (!model) {
        return 0;
    }
    MI_CpuClear32(object, sizeof(*object));
    Copy32(model, object, 0x30);
    if (object->model.textures) {
        void *block = object->model.textures;
        func_02007320(block);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
        object->model.textures = 0;
    }
    if (object->model.palettes) {
        void *block = object->model.palettes;
        func_02007320(block);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
        object->model.palettes = 0;
    }
    object->parent = parent;
    return func_0200ad58(object);
}
