#include "../game/shared_scene.h"
#include "../game/scene2d.h"
#include "game/animation_bank.h"
#include "../game/ov000_shared.h"
#include "../game/ov002_shared.h"

typedef short s16;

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

typedef struct {
    const char *unk0[1];
    const char *unk4[1];
    const char *unk8[1];
    char padc[4];
    int unk10[3];
    int unk1c[6];
    int unk34;
} Struct_ov002_0225edb4;

typedef struct {
    s16 x, y, z;
} VecFx16;

typedef struct {
    VecFx16 unk0[3];
} LightVectors;

typedef struct {
    SpriteFiles unk0[1];
} FileNames;

extern Struct_ov002_0225edb4 data_ov002_02273bf4[];
extern LightVectors data_ov002_022769e0;
extern FileNames data_ov002_022769d0;
extern const int data_ov002_02273bd4[1][2];

extern void *func_ov000_021b6e4c(const char *path);
extern unsigned char func_ov000_021b6dc0(G3dResFile *file);
extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern void func_02035268(G3dRenderObj *object, G3dModel *model);
extern void NNS_G3dGlbLightVector(unsigned int a, int x, int y, int z);
extern void NNS_G3dGlbLightColor(unsigned int a, unsigned int b);
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_0201c108(void);
extern void func_0201b930(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const char *const *paths, int extended,
    int paletteSize, void **loaded);
extern void func_ov002_022739d4(void);
extern void GX_DispOn(void);
extern void *func_0202d1bc(int a, int b, int c, int d);
extern void func_ov000_021b6550(int arg0);

static inline void *GetDictData(const G3dDict *dict, u32 index) {
    G3dDictEntryHeader *header = (G3dDictEntryHeader *)((u8 *)dict + dict->ofsEntry);

    return header->data + header->sizeUnit * index;
}

static inline void *GetModel(G3dMdlSet *set, u32 index) {
    return (u8 *)set + *(u32 *)GetDictData(&set->dict, index);
}

int func_ov002_0227344c(void) {
    Ov002_02261ca4 *work;
    Struct_ov002_0225edb4 *entry;
    int total;
    int i;
    int j;
    G3dResFile *file;
    int count;
    int objCount;

    work = &data_ov002_02276ae4;
    entry = &data_ov002_02273bf4[work->unka0_0];
    total = 0;
    for (i = 0; i < sizeof(entry->unk0) / sizeof(entry->unk0[0]); i++) {
        file = func_ov000_021b6e4c(entry->unk0[i]);
        count = func_ov000_021b6dc0(file);
        work->unk60[i] = file;
        for (j = total; j < count + total; j++) {
            work->unk54[j] = GetModel(NNS_G3dGetMdlSet(file), j - total);
            func_02035268(&work->unk0[j], work->unk54[j]);
        }
        total += count;
    }
    work->unka0_4 = (u8)total;
    work->unka0_12 = total;

    objCount = 0;
    total = 0;
    for (i = 0; i < sizeof(entry->unk4) / sizeof(entry->unk4[0]); i++) {
        Ov000_021b8e24 params;

        func_ov000_021b7abc(&params);
        params.unk0 = entry->unk4[i];
        params.unk4 = &work->unk60[i + 1];
        params.unk8 = work->unk54;
        params.unkC = &work->unk58[objCount];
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
        params.unk4 = &work->unk60[i + 2];
        params.unk8 = work->unk54;
        params.unkC = &work->unk58[objCount];
        params.unk10 = work->unk0;
        params.unk18 = &entry->unk1c[total];
        count = func_ov000_021b6c78(&params);
        objCount += count;
        total += count;
    }
    {
        LightVectors lights = data_ov002_022769e0;

        NNS_G3dGlbLightVector(0, lights.unk0[0].x, lights.unk0[0].y, lights.unk0[0].z);
        NNS_G3dGlbLightVector(1, lights.unk0[1].x, lights.unk0[1].y, lights.unk0[1].z);
        NNS_G3dGlbLightVector(2, lights.unk0[2].x, lights.unk0[2].y, lights.unk0[2].z);
        NNS_G3dGlbLightVector(3, 0, -0x93d, -0x93d);
    }
    NNS_G3dGlbLightColor(0, 0x7fff);
    NNS_G3dGlbLightColor(1, 0x494e);
    NNS_G3dGlbLightColor(2, 0x7fff);
    NNS_G3dGlbLightColor(3, 0x7fff);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x300010) | 0x200010;
    Layer_SetSpriteMapping(9, 2);
    {
        FileNames files = data_ov002_022769d0;

        for (i = 0; i < 1; i++) {
            func_0201c108();
            func_0201b930(&work->unk80[i], &work->unk84[i], &work->unk88[i], data_ov002_02273bd4[i][0], data_ov002_02273bd4[i][1], 2, files.unk0[i].paths, 1, 0x200, &work->unk8c[i]);
        }
    }
    func_ov002_022739d4();
    GX_DispOn();
    REG_DB_DISPCNT |= 0x10000;
    gSharedState.lastMusic = gSharedState.music;
    gSharedState.music = 0x2d;
    func_0202d1bc(0x2d, 1, 0, -1);
    func_ov000_021b6550(4);
    return 1;
}
