typedef struct VramBlock VramBlock;

typedef struct {
    char format;
    char pad1[7];
    const void *pixels;
    char padc[0x14];
} ModelTexture;

typedef struct {
    const void *colours;
    char pad4[4];
    unsigned int address;
} ModelPalette;

typedef struct {
    char pad0[0x14];
    ModelTexture *textures;
    ModelPalette *palettes;
    char pad1c[4];
    int textureCount;
    int paletteCount;
} Object;

extern VramBlock *TextureVram_FindReusableTexture(ModelTexture *query);
extern VramBlock *func_0200fef0(ModelPalette *query);
extern int func_0200fbe0(void *item, VramBlock *block, int kind, int unk3, int unk4);
extern int func_0200f344(void *item, Object *object, int kind, int unk3);

int func_0200f1b8(Object *object) {
    int i;
    ModelTexture *item;
    ModelPalette *palette;
    VramBlock *block;

    if (object == 0) {
        return 0;
    }
    item = object->textures;
    if (item == 0) {
        return 0;
    }
    for (i = 0; i < object->textureCount; i++, item++) {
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
    palette = object->palettes;
    if (palette != 0) {
        int j;

        for (j = 0; j < object->paletteCount; j++, palette++) {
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
