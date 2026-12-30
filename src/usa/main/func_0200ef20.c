#include "../game/object3d.h"

extern int func_0200f86c(void *resource, VramBlock *block, int kind);

int func_0200ef20(Object3d *object) {
    ModelPalette *palette;
    VramBlock *block;
    int i;
    ModelTexture *texture;

    if (object == 0) {
        return 0;
    }
    texture = object->model.textures;
    if (texture != 0) {
        for (i = 0; i < object->model.textureCount; i++, texture++) {
            if (texture->pixels != 0) {
                block = TextureVram_FindTextureBySource(texture);
                if (block != 0) {
                    func_0200f86c(texture, block, 0);
                }
            }
        }
    }
    palette = object->model.palettes;
    if (palette != 0) {
        for (i = 0; i < object->model.paletteCount; i++, palette++) {
            if (palette->colours != 0) {
                block = TextureVram_FindPaletteBySource(palette);
                if (block != 0) {
                    func_0200f86c(palette, block, 1);
                }
            }
        }
    }
    return 1;
}
