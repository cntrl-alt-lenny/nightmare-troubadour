typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define REG_BG0CNT (*(volatile u16 *)0x04000008)
#define REG_BG1CNT (*(volatile u16 *)0x0400000a)
#define REG_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_DISPCNT_SUB (*(volatile u32 *)0x04001000)
#define REG_BG0CNT_SUB (*(volatile u16 *)0x04001008)
#define REG_BG1CNT_SUB (*(volatile u16 *)0x0400100a)
#define REG_BG2CNT_SUB (*(volatile u16 *)0x0400100c)
#define REG_BG3CNT_SUB (*(volatile u16 *)0x0400100e)

typedef struct {
    u32 signature;
    u32 unk04, unk08;
    u16 headerSize;
    u16 blockCount;
} G3dResFile;

typedef struct {
    u16 sizeUnit;
    u16 ofsName;
    u8 data[4];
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
    char pad0[0x54];
} RenderObj;

typedef struct {
    void *unk0;
    char pad4[8];
} Unk021b8dec;

typedef struct {
    void *unk0;
    void *unk4;
} Unk021b8f88;

typedef struct {
    const char *unk0;
    G3dResFile **unk4;
    G3dModel **unk8;
    Unk021b8dec **unkc;
    RenderObj *unk10;
    int unk14;
    int *unk18;
    u32 unk1c_0 : 1;
    Unk021b8f88 *unk20;
} Unk021b8e24;

typedef struct GraphicsLoadRequest {
    void *file;
    int unk4;
    int map;
    int tileOffset;
    short paletteOffset;
    u16 spriteCount;
    u16 layer : 4;
    u16 unk14_4 : 1;
    u16 unk14_5 : 11;
    u16 unk16;
    u32 unk18_0 : 7;
    u32 unk18_7 : 7;
    u32 unk18_14 : 3;
    u32 unk18_17 : 15;
    int unk1c;
    int unk20;
} GraphicsLoadRequest;

typedef struct {
    int x;
    int y;
} Vec2;

typedef struct {
    RenderObj unk0[3];
    G3dModel *unkfc[3];
    Unk021b8dec *unk108[6];
    G3dResFile *unk120[8];
    int unk140[4];
    int unk150[4];
    CellAnimation *unk160[4];
    u8 pad170[0x14];
    void *unk184[4][2];
    u8 pad1a4[4];
    u32 unk1a8_0 : 1;
    u32 unk1a8_1 : 4;
    u32 unk1a8_5 : 6;
    u32 unk1a8_11 : 4;
    u32 unk1a8_15 : 8;
    u32 unk1a8_23 : 8;
    u32 unk1a8_31 : 1;
    u8 pad1ac[1];
    u8 unk1ad;
} UnkStruct_ov014_022601e0;

typedef struct {
    const char *unk0[1];
    const char *unk4[1];
    const char *unk8[1];
    const char *unkc[1];
    int unk10[3];
    int unk1c[3];
    int unk28[3];
} Struct_ov014_0225fccc;

extern UnkStruct_ov014_022601e0 data_ov014_022601e0;
extern Struct_ov014_0225fccc data_ov014_0225fccc[];
extern const char data_ov014_02260154[];
extern const char data_ov014_0226016c[];
extern const char data_ov014_02260188[];
extern const char data_ov014_0226019c[];
extern const char data_ov014_022601b8[];
extern char *data_ov014_0225fd00[][4];
extern Vec2 data_ov014_0225fca4[];

extern void *func_ov000_021b8ff8(const char *path);
extern unsigned char func_ov000_021b8f6c(G3dResFile *file);
extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern void func_020373f4(RenderObj *obj, void *model);
extern void func_ov000_021b9c68(void *dest);
extern int func_ov000_021b8e24(Unk021b8e24 *arg0);
extern void NNS_G3dGlbLightVector(unsigned int a, int x, int y, int z);
extern void NNS_G3dGlbLightColor(unsigned int a, unsigned int b);
extern void G3d_SetDefaultPolygonAttributes(int lights, int polygonMode, int cull, int polygonId, int alpha, int miscFlags);
extern void G3d_SetAllLightMasks(G3dModel *model, int lights);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void Ov000_ShowPlanes(int screen, int planes);
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_0201c2f8(void);
extern void func_0201bb2c(int *arg0, int *arg1, void *arg2, int arg3, int arg4, int arg5, char **arg6, int arg7, int arg8, void **arg9);
extern void func_ov014_0225fc5c(void);
extern void GX_DispOn(void);

static inline void *GetDictData(const G3dDict *dict, u32 index) {
    G3dDictEntryHeader *header = (G3dDictEntryHeader *)((u8 *)dict + dict->ofsEntry);

    return header->data + header->sizeUnit * index;
}

static inline G3dModel *GetModel(G3dMdlSet *set, u32 index) {
    return (G3dModel *)((u8 *)set + *(u32 *)GetDictData(&set->dict, index));
}

int func_ov014_0225f278(void) {
    UnkStruct_ov014_022601e0 *work;
    Struct_ov014_0225fccc *entry;
    int total;
    int i;
    int j;
    G3dResFile *file;
    int count;
    int objCount;

    work = &data_ov014_022601e0;
    entry = &data_ov014_0225fccc[work->unk1a8_11];
    total = 0;
    for (i = 0; i < sizeof(entry->unk0) / sizeof(entry->unk0[0]); i++) {
        file = func_ov000_021b8ff8(entry->unk0[i]);
        count = func_ov000_021b8f6c(file);
        work->unk120[i] = file;
        for (j = total; j < count + total; j++) {
            work->unkfc[j] = GetModel(NNS_G3dGetMdlSet(file), j - total);
            func_020373f4(&work->unk0[j], work->unkfc[j]);
        }
        total += count;
    }
    work->unk1a8_15 = (u8)total;
    work->unk1a8_23 = total;

    objCount = 0;
    total = 0;
    for (i = 0; i < sizeof(entry->unk4) / sizeof(entry->unk4[0]); i++) {
        Unk021b8e24 params;

        func_ov000_021b9c68(&params);
        params.unk0 = entry->unk4[i];
        params.unk4 = &work->unk120[i + 1];
        params.unk8 = work->unkfc;
        params.unkc = &work->unk108[objCount];
        params.unk10 = work->unk0;
        params.unk18 = &entry->unk10[total];
        count = func_ov000_021b8e24(&params);
        objCount += count;
        total += count;
    }
    total = 0;
    for (i = 0; i < sizeof(entry->unk8) / sizeof(entry->unk8[0]); i++) {
        Unk021b8e24 params;

        func_ov000_021b9c68(&params);
        params.unk0 = entry->unk8[i];
        params.unk4 = &work->unk120[i + 2];
        params.unk8 = work->unkfc;
        params.unkc = &work->unk108[objCount];
        params.unk10 = work->unk0;
        params.unk18 = &entry->unk1c[total];
        count = func_ov000_021b8e24(&params);
        objCount += count;
        total += count;
    }
    total = 0;
    for (i = 0; i < sizeof(entry->unkc) / sizeof(entry->unkc[0]); i++) {
        Unk021b8e24 params;

        func_ov000_021b9c68(&params);
        params.unk0 = entry->unkc[i];
        params.unk4 = &work->unk120[i + 3];
        params.unk8 = work->unkfc;
        params.unkc = &work->unk108[objCount];
        params.unk10 = work->unk0;
        params.unk18 = &entry->unk28[total];
        count = func_ov000_021b8e24(&params);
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

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov014_02260154, 4);
        load.layer = 1;
        load.unk18_0 = 0;
        load.unk18_7 = 0;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = 0;
        load.unk14_4 = 1;
        load.unk18_14 = 3;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }

    REG_BG0CNT_SUB = (REG_BG0CNT_SUB & 0x43) | 0x2004;
    REG_BG1CNT_SUB = (REG_BG1CNT_SUB & 0x43) | 0x2184;
    REG_BG2CNT_SUB = (REG_BG2CNT_SUB & 0x43) | 0x294;
    REG_BG3CNT_SUB = (REG_BG3CNT_SUB & 0x43) | 0x394;
    REG_BG0CNT_SUB &= ~3;
    REG_BG1CNT_SUB &= ~3;
    REG_BG2CNT_SUB = (REG_BG2CNT_SUB & ~3) | 3;
    REG_BG3CNT_SUB = (REG_BG3CNT_SUB & ~3) | 3;
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov014_0226016c, 4);
        load.layer = 5;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = 0;
        load.unk18_0 = 0;
        load.unk18_7 = 0;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov014_02260188, 4);
        load.layer = 6;
        load.unk18_0 = 0;
        load.unk18_7 = 0;
        load.map = 0;
        load.tileOffset = 0x41c0;
        load.paletteOffset = 0;
        load.unk14_4 = 1;
        load.unk18_14 = 3;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov014_0226019c, 4);
        load.layer = 7;
        load.unk18_0 = 0;
        load.unk18_7 = 0;
        load.unk18_14 = 2;
        load.map = 0;
        load.tileOffset = 0x5800;
        load.paletteOffset = 0x400;
        load.unk14_4 = 1;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov014_022601b8, 4);
        load.layer = 8;
        load.unk18_0 = 0;
        load.unk18_7 = 0;
        load.map = 0;
        load.tileOffset = 0;
        load.paletteOffset = 0x200;
        load.unk14_4 = 1;
        load.unk18_14 = 3;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }

    Ov000_ShowPlanes(1, 0xa);
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & 0xffcfffef) | 0x200010;
    Layer_SetSpriteMapping(9, 2);
    {
        int i;

        for (i = 0; i < 4; i++) {
            func_0201c2f8();
            func_0201bb2c(&work->unk140[i], &work->unk150[i], &work->unk160[i], data_ov014_0225fca4[i].x, data_ov014_0225fca4[i].y, 2, data_ov014_0225fd00[i], 1, 0x200, work->unk184[i]);
        }
    }
    func_ov014_0225fc5c();
    GX_DispOn();
    REG_DISPCNT_SUB |= 0x10000;
    return 1;
}
