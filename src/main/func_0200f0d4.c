typedef unsigned int u32;

typedef struct VramBlock VramBlock;

typedef struct {
    char pad0[8];
    const void *pixels;
    char padc[0x14];
} ModelTexture;

typedef struct {
    const void *colours;
    char pad4[4];
    u32 address;
} ModelPalette;

typedef struct {
    char pad0[0x14];
    ModelTexture *textures;
    ModelPalette *palettes;
    char pad1c[4];
    int textureCount;
    int paletteCount;
} Object3d;

extern VramBlock *TextureVram_FindTextureBySource(ModelTexture *texture);
extern VramBlock *TextureVram_FindPaletteBySource(ModelPalette *palette);
extern int func_0200fa20(void *resource, VramBlock *block, int kind);

int func_0200f0d4(Object3d *object) {
    ModelPalette *palette;
    VramBlock *block;
    int i;
    ModelTexture *texture;

    if (object == 0) {
        return 0;
    }
    texture = object->textures;
    if (texture != 0) {
        for (i = 0; i < object->textureCount; i++, texture++) {
            if (texture->pixels != 0) {
                block = TextureVram_FindTextureBySource(texture);
                if (block != 0) {
                    func_0200fa20(texture, block, 0);
                }
            }
        }
    }
    palette = object->palettes;
    if (palette != 0) {
        for (i = 0; i < object->paletteCount; i++, palette++) {
            if (palette->colours != 0) {
                block = TextureVram_FindPaletteBySource(palette);
                if (block != 0) {
                    func_0200fa20(palette, block, 1);
                }
            }
        }
    }
    return 1;
}
