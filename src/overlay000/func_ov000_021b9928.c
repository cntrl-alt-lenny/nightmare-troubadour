typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x2c];
    char *unk2c;
} HeapInfo;

typedef struct {
    char unk0[5];
} ImageName;

typedef struct {
    char unk0[8];
} PaletteName;

typedef struct {
    u32 tag;
    u32 size;
    u8 unk8;
    u8 unk9;
    u8 unka;
    u8 unkb;
    u16 unkc;
    u16 unke;
    int unk10;
    u8 unk14[4];
} ImageBlock;

typedef struct {
    u32 tag;
    u32 size;
    int unk8;
    u8 unkc[4];
} PaletteBlock;

typedef struct {
    u32 unk0;
    u32 unk4;
} ImageData;

typedef struct {
    u16 unk0;
    u16 unk2;
} PaletteData;

typedef struct {
    u16 unk0;
    u16 unk2;
    ImageData unk4;
    char unkc[0x10];
} ImageEntry;

typedef struct {
    u16 unk0;
    u16 unk2;
    PaletteData unk4;
    char unk8[0x10];
} PaletteEntry;

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 unk8[4];
    ImageEntry unkc;
} ImageDict;

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 unk8[4];
    PaletteEntry unkc;
} PaletteDict;

typedef struct {
    u32 unk0;
    u32 unk4;
    char pad8[4];
    u16 unkc;
    char pade[6];
    int unk14;
    char pad18[4];
    u16 unk1c;
    char pad1e[6];
    int unk24;
    int unk28;
    char pad2c[4];
    u16 unk30;
    char pad32[2];
    u16 unk34;
    char pad36[2];
    int unk38;
    ImageDict unk3c;
    PaletteDict unk64;
} Texture;

typedef union {
    short s;
    u16 u;
} FillValue;

extern HeapInfo data_02096f64;
extern ImageName data_ov000_02257f48;
extern PaletteName data_ov000_02257f50;
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *arg0, int arg1);
extern void MIi_CpuClear16(u16 value, void *dest, u32 size);
extern int func_ov000_021b9b1c(void *file, Texture *texture, ImageBlock **image, PaletteBlock **palette);

Texture *func_ov000_021b9928(void *file)
{
    Texture *texture;
    ImageEntry *imageEntry;
    ImageData *imageData;
    PaletteDict *paletteDict;
    PaletteEntry *paletteEntry;
    PaletteData *paletteData;
    char *name;
    ImageDict *imageDict;
    ImageBlock *image;
    PaletteBlock *palette;
    FillValue imageFill;
    FillValue paletteFill;

    texture = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, sizeof(Texture), 4);
    if (texture != 0)
        func_02007564(texture, 0);
    imageDict = &texture->unk3c;
    imageEntry = &imageDict->unkc;
    func_ov000_021b9b1c(file, texture, &image, &palette);

    imageEntry->unk2 = 0xc;
    imageData = &imageEntry->unk4;
    paletteEntry = &texture->unk64.unkc;
    paletteData = &paletteEntry->unk4;
    name = (char *)imageEntry + imageEntry->unk2;
    imageFill.s = 0;
    MIi_CpuClear16(imageFill.u, name, 0x10);
    *(ImageName *)name = data_ov000_02257f48;

    texture->unk0 = 0x30584554;
    texture->unk4 = 0x48;
    texture->unk3c.unk1 = 1;
    texture->unk3c.unk6 = 0xc;
    texture->unk3c.unk2 = 0x24;
    imageDict->unkc.unk0 = 0x1c;
    imageEntry->unk4.unk0 = (image->unka << 20) | (image->unk9 << 23) | (image->unk8 << 26);
    if (image->unkc == (8 << image->unka) && image->unke == (8 << image->unk9))
        imageData->unk4 = 0x80000000;
    else
        imageData->unk4 = image->unkc | (image->unke << 11);

    texture->unk34 = 0x64;
    paletteEntry->unk2 = 8;
    name = (char *)paletteEntry + paletteEntry->unk2;
    paletteFill.s = 0;
    MIi_CpuClear16(paletteFill.u, name, 0x10);
    *(PaletteName *)name = data_ov000_02257f50;

    paletteEntry->unk0 = 0x18;
    paletteDict = &texture->unk64;
    paletteDict->unk1 = 1;
    paletteDict->unk6 = 0xc;
    paletteDict->unk2 = 0x24;
    paletteData->unk2 = image->unk8 == 2 ? 1 : 0;
    paletteData->unk0 = 0;
    return texture;
}
