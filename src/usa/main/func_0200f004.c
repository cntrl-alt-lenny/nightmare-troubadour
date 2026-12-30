#include "../game/object3d.h"

extern VramBlock *TextureVram_FindReusableTexture(ModelTexture *query);
extern VramBlock *func_0200fd3c(ModelPalette *query);
extern int func_0200fa2c(void *item, VramBlock *block, int kind, int unk3, int unk4);
extern int func_0200f190(void *item, Object3d *object, int kind, int unk3);

int func_0200f004(Object3d *object) {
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
                if (!func_0200fa2c(item, block, 0, 0, 0)) {
                    return 0;
                }
            } else {
                if (!func_0200f190(item, object, 0, 0)) {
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
                block = func_0200fd3c(palette);
                if (block != 0) {
                    if (!func_0200fa2c(palette, block, 1, 0, 0)) {
                        return 0;
                    }
                } else {
                    if (!func_0200f190(palette, object, 1, 0)) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
