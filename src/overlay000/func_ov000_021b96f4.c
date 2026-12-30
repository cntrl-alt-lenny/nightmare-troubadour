#include "game/memory_clear.h"
#include <nnsys/fnd_heap.h>
#include "game/main_shared.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* This dictionary entry holds two halfwords. PaletteData in main_shared.h holds three words. */
typedef struct {
    u16 unk0;
    u16 unk2;
} TexturePaletteEntry;

typedef struct {
    char unk0[5];
} ImageName;

typedef struct {
    char unk0[8];
} PaletteName;

typedef struct {
    char *unk0;
    int unk4;
    char *unk8;
    int unkc;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
} TextureInfo;

typedef struct {
    u32 unk0;
    u32 unk4;
} ImageData;

typedef struct {
    u16 unk0;
    u16 unk2;
    ImageData unk4;
    char unkc[0x10];
} ImageEntry;

typedef struct {
    u16 unk0;
    u16 unk2;
    TexturePaletteEntry unk4;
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
    char pad18[0x18];
    u16 unk30;
    char pad32[2];
    u16 unk34;
    char pad36[2];
    int unk38;
    ImageDict unk3c;
    PaletteDict unk64;
} Texture;

extern ImageName data_ov000_02257f48;
extern PaletteName data_ov000_02257f50;
extern void func_02007564(void *block, int group);

Texture *func_ov000_021b96f4(TextureInfo *info)
{
    Texture *texture;
    ImageEntry *imageEntry;
    ImageData *imageData;
    PaletteDict *paletteDict;
    PaletteEntry *paletteEntry;
    TexturePaletteEntry *paletteData;
    char *name;
    ImageDict *imageDict;

    texture = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, sizeof(Texture), 4);
    if (texture != 0) {
        func_02007564(texture, 0);
    }
    {
        ImageDict *dict = &texture->unk3c;

        imageEntry = &dict->unkc;
        imageDict = dict;
        imageData = &imageEntry->unk4;
        paletteEntry = &texture->unk64.unkc;
        paletteData = &paletteEntry->unk4;
        MI_CpuClear32(texture, 0x48);
    }

    texture->unk30 = (info->unkc + 7) >> 3;
    texture->unk38 = info->unk8 - (char *)texture;
    texture->unkc = (info->unk4 + 7) >> 3;
    texture->unk14 = info->unk0 - (char *)texture;

    imageEntry->unk2 = 0xc;
    name = (char *)imageEntry + imageEntry->unk2;
    MI_CpuClear16(name, 0x10);
    *(ImageName *)name = data_ov000_02257f48;

    texture->unk0 = 0x30584554;
    texture->unk4 = 0x48;
    texture->unk3c.unk1 = 1;
    texture->unk3c.unk6 = 0xc;
    texture->unk3c.unk2 = 0x24;
    imageDict->unkc.unk0 = 0x1c;
    imageEntry->unk4.unk0 = (info->unk14 << 20) | (info->unk18 << 23) | (info->unk10 << 26) | (info->unk24 << 29);
    if (info->unk1c == (8 << info->unk14) && info->unk20 == (8 << info->unk18)) {
        imageData->unk4 = 0x80000000;
    } else {
        imageData->unk4 = info->unk1c | (info->unk20 << 11);
    }

    texture->unk34 = 0x64;
    paletteEntry->unk2 = 8;
    name = (char *)paletteEntry + paletteEntry->unk2;
    MI_CpuClear16(name, 0x10);
    *(PaletteName *)name = data_ov000_02257f50;

    paletteEntry->unk0 = 0x18;
    paletteDict = &texture->unk64;
    paletteDict->unk1 = 1;
    paletteDict->unk6 = 0xc;
    paletteDict->unk2 = 0x24;
    paletteData->unk2 = info->unk10 == 2 ? 1 : 0;
    paletteData->unk0 = 0;
    return texture;
}
