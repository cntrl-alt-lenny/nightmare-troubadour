#include "../game/background_load.h"
#include "../game/scene2d.h"
#include "game/animation_bank.h"
#include "../game/ov014_shared.h"
#include "../game/ov000_shared.h"
#include "../game/main_shared.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 sizeUnit;
    u16 ofsName;
    u8 data[4]; /* First entry. The dictionary stores sizeUnit bytes per entry. */
} G3dDictEntryHeader;

typedef struct {
    u8 revision;
    u8 numEntry;
    u16 sizeDictBlk;
    u16 unk4;
    u16 ofsEntry;
} G3dDict;

typedef struct {
    u32 kind;
    u32 size;
    G3dDict dict;
} G3dMdlSet;

typedef struct G3dModel G3dModel;
typedef struct CellAnimation CellAnimation;

typedef struct {
    const char *unk0[1];
    const char *unk4[1];
    const char *unk8[1];
    const char *unkc[1];
    int unk10[3];
    int unk1c[3];
    int unk28[3];
} Struct_ov014_0225fccc;

extern Struct_ov014_0225fccc data_ov014_02274acc[];
extern const char data_ov014_02274e44[];
extern const char data_ov014_02274e5c[];
extern const char data_ov014_02274e78[];
extern const char data_ov014_02274e8c[];
extern const char data_ov014_02274ea8[];
extern SpriteFiles data_ov014_02274b00[];

extern void *func_ov000_021b6e4c(const char *path);
extern unsigned char func_ov000_021b6dc0(G3dResFile *file);
extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern void func_02035268(G3dRenderObj *object, G3dModel *model);
extern void NNS_G3dGlbLightVector(unsigned int a, int x, int y, int z);
extern void NNS_G3dGlbLightColor(unsigned int a, unsigned int b);
extern void G3d_SetDefaultPolygonAttributes(int lights, int polygonMode, int cull, int polygonId, int alpha, int miscFlags);
extern void G3d_SetAllLightMasks(G3dModel *model, int lights);
extern void *func_02006c8c(const char *path, int mode);
extern void func_02006c64(void *arg0);
extern void Ov000_ShowPlanes(int screen, int planes);
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_0201c108(void);
extern void func_0201b930(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const char *const *paths, int extended,
    int paletteSize, void **loaded);
extern void func_ov014_02274a5c(void);
extern void GX_DispOn(void);

static inline void *GetDictData(const G3dDict *dict, u32 index) {
    G3dDictEntryHeader *header = (G3dDictEntryHeader *)((u8 *)dict + dict->ofsEntry);

    return header->data + header->sizeUnit * index;
}

static inline G3dModel *GetModel(G3dMdlSet *set, u32 index) {
    return (G3dModel *)((u8 *)set + *(u32 *)GetDictData(&set->dict, index));
}

int func_ov014_02274078(void) {
    Ov014_022601e0 *work;
    Struct_ov014_0225fccc *entry;
    int total;
    int i;
    int j;
    G3dResFile *file;
    int count;
    int objCount;

    work = &data_ov014_02274ec0;
    entry = &data_ov014_02274acc[work->unk1a8_11];
    total = 0;
    for (i = 0; i < sizeof(entry->unk0) / sizeof(entry->unk0[0]); i++) {
        file = func_ov000_021b6e4c(entry->unk0[i]);
        count = func_ov000_021b6dc0(file);
        work->unk120[i] = file;
        for (j = total; j < count + total; j++) {
            work->unkfc[j] = GetModel(NNS_G3dGetMdlSet(file), j - total);
            func_02035268(&work->unk0[j], work->unkfc[j]);
        }
        total += count;
    }
    work->unk1a8_15 = (u8)total;
    work->unk1a8_23 = total;

    objCount = 0;
    total = 0;
    for (i = 0; i < sizeof(entry->unk4) / sizeof(entry->unk4[0]); i++) {
        Ov000_021b8e24 params;

        func_ov000_021b7abc(&params);
        params.unk0 = entry->unk4[i];
        params.unk4 = &work->unk120[i + 1];
        params.unk8 = work->unkfc;
        params.unkC = &work->unk108[objCount];
        params.unk10 = work->unk0;
        params.unk18 = &entry->unk10[total];
        count = func_ov000_021b6c78(&params);
        objCount += count;
        total += count;
    }
    total = 0;
    for (i = 0; i < sizeof(entry->unk8) / sizeof(entry->unk8[0]); i++) {
        Ov000_021b8e24 params;

        func_ov000_021b7abc(&params);
        params.unk0 = entry->unk8[i];
        params.unk4 = &work->unk120[i + 2];
        params.unk8 = work->unkfc;
        params.unkC = &work->unk108[objCount];
        params.unk10 = work->unk0;
        params.unk18 = &entry->unk1c[total];
        count = func_ov000_021b6c78(&params);
        objCount += count;
        total += count;
    }
    total = 0;
    for (i = 0; i < sizeof(entry->unkc) / sizeof(entry->unkc[0]); i++) {
        Ov000_021b8e24 params;

        func_ov000_021b7abc(&params);
        params.unk0 = entry->unkc[i];
        params.unk4 = &work->unk120[i + 3];
        params.unk8 = work->unkfc;
        params.unkC = &work->unk108[objCount];
        params.unk10 = work->unk0;
        params.unk18 = &entry->unk28[total];
        count = func_ov000_021b6c78(&params);
        objCount += count;
        total += count;
    }

    NNS_G3dGlbLightVector(0, 0, 0, -0x1000);
    NNS_G3dGlbLightVector(1, -0x93d, -0x93d, 0x93d);
    NNS_G3dGlbLightVector(2, 0x93d, -0x93d, 0x93d);
    NNS_G3dGlbLightVector(3, 0, -0x93d, -0x93d);
    NNS_G3dGlbLightColor(0, 0x7fff);
    NNS_G3dGlbLightColor(1, 0x7fff);
    NNS_G3dGlbLightColor(2, 0x7fff);
    NNS_G3dGlbLightColor(3, 0x7fff);
    G3d_SetDefaultPolygonAttributes(7, 0, 2, 0, 0x1f, 0x800);
    for (i = 0; i < work->unk1a8_23; i++) {
        G3d_SetAllLightMasks(work->unkfc[i], 7);
    }

    REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x2084;
    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x190;
    REG_BG0CNT = (REG_BG0CNT & ~3) | 3;
    REG_BG1CNT = (REG_BG1CNT & ~3) | 1;
    REG_BG2CNT &= ~3;
    {
        GraphicsLoadRequest load;

        func_0201b900(&load);
        load.file = func_02006c8c(data_ov014_02274e44, 4);
        load.layer = 1;
        load.x = 0;
        load.y = 0;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = 0;
        load.useExtendedPalette = 1;
        load.extendedSlot = 3;
        GraphicsLoad_Run(&load);
        func_02006c64(load.file);
    }

    REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x2004;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x2184;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x294;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x394;
    REG_DB_BG0CNT &= ~3;
    REG_DB_BG1CNT &= ~3;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~3) | 3;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~3) | 3;
    {
        GraphicsLoadRequest load;

        func_0201b900(&load);
        load.file = func_02006c8c(data_ov014_02274e5c, 4);
        load.layer = 5;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = 0;
        load.x = 0;
        load.y = 0;
        GraphicsLoad_Run(&load);
        func_02006c64(load.file);
    }
    {
        GraphicsLoadRequest load;

        func_0201b900(&load);
        load.file = func_02006c8c(data_ov014_02274e78, 4);
        load.layer = 6;
        load.x = 0;
        load.y = 0;
        load.map = 0;
        load.tileOffset = 0x41c0;
        load.paletteOffset = 0;
        load.useExtendedPalette = 1;
        load.extendedSlot = 3;
        GraphicsLoad_Run(&load);
        func_02006c64(load.file);
    }
    {
        GraphicsLoadRequest load;

        func_0201b900(&load);
        load.file = func_02006c8c(data_ov014_02274e8c, 4);
        load.layer = 7;
        load.x = 0;
        load.y = 0;
        load.extendedSlot = 2;
        load.map = 0;
        load.tileOffset = 0x5800;
        load.paletteOffset = 0x400;
        load.useExtendedPalette = 1;
        GraphicsLoad_Run(&load);
        func_02006c64(load.file);
    }
    {
        GraphicsLoadRequest load;

        func_0201b900(&load);
        load.file = func_02006c8c(data_ov014_02274ea8, 4);
        load.layer = 8;
        load.x = 0;
        load.y = 0;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = 0x200;
        load.useExtendedPalette = 1;
        load.extendedSlot = 3;
        GraphicsLoad_Run(&load);
        func_02006c64(load.file);
    }

    Ov000_ShowPlanes(1, 0xa);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & 0xffcfffef) | 0x200010;
    Layer_SetSpriteMapping(9, 2);
    {
        int i;

        for (i = 0; i < 4; i++) {
            func_0201c108();
            func_0201b930(&work->unk140[i], &work->unk150[i], &work->unk160[i], data_ov014_02274aa4[i].x, data_ov014_02274aa4[i].y, 2, data_ov014_02274b00[i].paths, 1, 0x200, work->unk184[i]);
        }
    }
    func_ov014_02274a5c();
    GX_DispOn();
    REG_DB_DISPCNT |= 0x10000;
    return 1;
}
