typedef unsigned short u16;
typedef unsigned int u32;

typedef struct G3dDictionary G3dDictionary;
typedef struct G3dResName G3dResName;

typedef struct {
    char pad0[0x2c];
    u32 unk2c;
    char pad30[4];
    u16 paletteDictOffset;
} TextureResource;

typedef struct {
    u16 offset;
    u16 flags;
} PaletteData;

typedef struct {
    char pad0[0x14];
    u32 unk14;
} MaterialResult;

extern void *NNS_G3dGetResDataByName(const G3dDictionary *dict, const G3dResName *name);

void func_0203d220(TextureResource *texture, const G3dResName *name, MaterialResult *result) {
    PaletteData *palette = NNS_G3dGetResDataByName(
        (G3dDictionary *)((char *)texture + texture->paletteDictOffset), name);
    u16 base = texture->unk2c;
    u16 offset = palette->offset;

    if (!(palette->flags & 1)) {
        offset >>= 1;
        base >>= 1;
    }
    result->unk14 = offset + base;
}
