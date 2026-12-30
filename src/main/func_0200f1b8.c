#include "game/object3d.h"

extern VramBlock *TextureVram_FindReusableTexture(ModelTexture *query);
extern VramBlock *func_0200fef0(ModelPalette *query);
extern int func_0200fbe0(void *item, VramBlock *block, int kind, int unk3, int unk4);
extern int func_0200f344(void *item, Object3d *object, int kind, int unk3);

int func_0200f1b8(Object3d *object) {
    int i;
    ModelTexture *item;
    ModelPalette *palette;
    VramBlock *block;

    if (object == 0) {
        return 0;
    }
    item = object->model.textures;
    if (item == 0) {
        return 0;
    }
    for (i = 0; i < object->model.textureCount; i++, item++) {
        if (item->pixels != 0) {
            block = TextureVram_FindReusableTexture(item);
            if (block != 0) {
                if (!func_0200fbe0(item, block, 0, 0, 0)) {
                    return 0;
                }
            } else {
                if (!func_0200f344(item, object, 0, 0)) {
                    return 0;
                }
            }
        }
    }
    palette = object->model.palettes;
    if (palette != 0) {
        int j;

        for (j = 0; j < object->model.paletteCount; j++, palette++) {
            if (palette->colours != 0) {
                block = func_0200fef0(palette);
                if (block != 0) {
                    if (!func_0200fbe0(palette, block, 1, 0, 0)) {
                        return 0;
                    }
                } else {
                    if (!func_0200f344(palette, object, 1, 0)) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
