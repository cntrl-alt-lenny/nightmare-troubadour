typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_BG0CNT (*(volatile u16 *)0x04000008)
#define REG_BG1CNT (*(volatile u16 *)0x0400000a)
#define REG_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_BG3CNT (*(volatile u16 *)0x0400000e)
#define REG_BLDCNT ((volatile u16 *)0x04000050)
#define REG_MASTER_BRIGHT ((u16 *)0x0400006c)
#define REG_DISPCNT_SUB (*(volatile u32 *)0x04001000)
#define REG_BG0CNT_SUB (*(volatile u16 *)0x04001008)
#define REG_BG1CNT_SUB (*(volatile u16 *)0x0400100a)
#define REG_BG2CNT_SUB (*(volatile u16 *)0x0400100c)
#define REG_BG3CNT_SUB (*(volatile u16 *)0x0400100e)
#define REG_DB_BLDCNT ((volatile u16 *)0x04001050)
#define REG_DB_MASTER_BRIGHT ((u16 *)0x0400106c)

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
    u8 pad0[0x78];
    int pictureOffset;
    int paletteOffset;
    u8 pad80[0x18];
    u32 person : 8;
    u32 expression : 4;
    u32 layer : 5;
    u32 priority : 2;
    u32 order : 5;
    u32 extendedPalette : 1;
    u32 talking : 1;
    u32 blinking : 1;
    u32 shown : 1;
    u32 unk98_28 : 4;
    u32 unk9C;
} Portrait;

typedef struct {
    RenderObj unk0[8];
    G3dModel *unk2a0[8];
    Unk021b8f88 unk2c0[4];
    Unk021b8dec *unk2e0[8];
    G3dResFile *unk300[2];
    G3dResFile *unk308[2];
    G3dResFile *unk310[2];
    int unk318;
    int unk31c[3];
    int unk328[3];
    CellAnimation *unk334[5];
    CellAnimation *unk348[11];
    void *unk374[4];
    void *unk384[4];
    u8 pad394[0x13c];
    Portrait unk4d0;
    u8 pad570[0x654];
    u32 unkBC4_0 : 8;
    u32 unkBC4_8 : 8;
    u32 unkBC4_16 : 1;
    u32 unkBC4_17 : 8;
    u32 unkBC4_25 : 7;
    u8 padbc8[8];
    int unkbd0;
} Unk0226ba90;

typedef struct {
    int unk0;
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

typedef struct {
    int unk0[2];
} ModelIds;

typedef struct {
    char *unk0[4];
} FileNames;

extern Unk0226ba90 data_ov015_0226ba90;
extern Struct_02096fa8 data_02096fa8;
extern HeapInfo data_02096f64;
extern GraphicsLoadRequest data_ov015_0226ba48;
extern GraphicsLoadRequest data_ov015_0226ba6c;
extern const ModelIds data_ov015_0226a120;
extern const ModelIds data_ov015_0226a130;
extern const FileNames data_ov015_0226a1a8;
extern const FileNames data_ov015_0226a1c8;
extern const char data_ov015_0226a34c[];
extern const char data_ov015_0226a364[];
extern const char data_ov015_0226a37c[];
extern const char data_ov015_0226a394[];
extern const char data_ov015_0226a3ac[];
extern const char data_ov015_0226a3c8[];
extern const char data_ov015_0226a3e4[];
extern const char data_ov015_0226a400[];
extern const char data_ov015_0226a41c[];
extern const char data_ov015_0226a43c[];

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
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_0201c2f8(void);
extern void func_0201bb2c(int *arg0, int *arg1, void *arg2, int arg3, int arg4, int arg5, char **arg6, int arg7, int arg8, void **arg9);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern void *func_02006d98(const char *path, int mode);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void Ov000_ShowPlanes(int screen, int planes);
extern void func_ov015_022681ec(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5);
extern void func_ov000_021b7c9c(int screen, int first, int second);
extern void func_ov000_021b7ce8(int screen, int first, int second);
extern void func_ov000_021b7c58(int screen, int first, int second);
extern int func_0201b798(void *file);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *arg0, int arg1);
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);
extern void DC_StoreRange(const void *start, u32 size);
extern void GX_LoadBGPltt(void *src, int offset, unsigned int size);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *p);
extern void func_ov015_02268cfc(void);
extern void func_ov015_02268328(int force);
extern void func_ov000_021c1af0(Portrait *portrait);
extern void Ov000_SetPortraitPosition(Portrait *portrait, int x, int y);
extern void GXx_SetMasterBrightness_(unsigned short *reg, int brightness);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void GX_DispOn(void);

static inline void *GetDictData(const G3dDict *dict, u32 index) {
    G3dDictEntryHeader *header = (G3dDictEntryHeader *)((u8 *)dict + dict->ofsEntry);

    return header->data + header->sizeUnit * index;
}

static inline G3dModel *GetModel(G3dMdlSet *set, u32 index) {
    return (G3dModel *)((u8 *)set + *(u32 *)GetDictData(&set->dict, index));
}

int func_ov015_02267858(void) {
    Unk0226ba90 *work = &data_ov015_0226ba90;
    int i;
    G3dResFile *file;
    int count;
    int total;

    file = func_ov000_021b8ff8(data_ov015_0226a34c);
    work->unk300[0] = file;
    count = func_ov000_021b8f6c(file);
    for (i = 0; i < count; i++) {
        work->unk2a0[i] = GetModel(NNS_G3dGetMdlSet(file), i);
        func_020373f4(&work->unk0[i], work->unk2a0[i]);
    }
    work->unkBC4_8 = i;

    total = 0;
    {
        ModelIds ids = data_ov015_0226a130;
        Unk021b8e24 params;

        func_ov000_021b9c68(&params);
        params.unk0 = data_ov015_0226a364;
        params.unk4 = work->unk308;
        params.unk8 = work->unk2a0;
        params.unkc = &work->unk2e0[total];
        params.unk10 = work->unk0;
        params.unk18 = ids.unk0;
        params.unk20 = &work->unk2c0[total];
        total += func_ov000_021b8e24(&params);
    }
    {
        ModelIds ids = data_ov015_0226a120;
        Unk021b8e24 params;

        func_ov000_021b9c68(&params);
        params.unk0 = data_ov015_0226a37c;
        params.unk4 = work->unk310;
        params.unk8 = work->unk2a0;
        params.unkc = &work->unk2e0[total];
        params.unk10 = work->unk0;
        params.unk18 = ids.unk0;
        params.unk20 = &work->unk2c0[total];
        total += func_ov000_021b8e24(&params);
    }
    work->unk318 = total;

    NNS_G3dGlbLightVector(0, -0x93d, -0x93d, -0x93d);
    NNS_G3dGlbLightVector(1, 0x93d, -0x93d, 0x93d);
    NNS_G3dGlbLightVector(2, 0, 0, -0x1000);
    NNS_G3dGlbLightVector(3, 0, -0x93d, -0x93d);
    NNS_G3dGlbLightColor(0, 0x7fff);
    NNS_G3dGlbLightColor(1, 0x7fff);
    NNS_G3dGlbLightColor(2, 0x7fff);
    NNS_G3dGlbLightColor(3, 0x7fff);
    G3d_SetDefaultPolygonAttributes(7, 0, 2, 0, 0x1f, 0x800);
    for (i = 0; i < work->unkBC4_8; i++) {
        G3d_SetAllLightMasks(work->unk2a0[i], 7);
    }

    REG_DISPCNT = (REG_DISPCNT & 0xffcfffef) | 0x200010;
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & 0xffcfffef) | 0x200010;
    Layer_SetSpriteMapping(4, 2);
    Layer_SetSpriteMapping(9, 2);
    {
        FileNames files = data_ov015_0226a1a8;

        func_0201c2f8();
        func_0201bb2c(&work->unk31c[0], &work->unk328[0], work->unk334, 0x80, 0, 1, files.unk0, 0, 0x200, work->unk374);
    }
    if (data_02096fa8.unk4_0 != 0) {
        FileNames files = data_ov015_0226a1c8;

        func_0201c2f8();
        func_0201bb2c(&work->unk31c[2], &work->unk328[2], work->unk348, 0xe800, 0x200, 2, files.unk0, 1, 0x200, work->unk384);
    }

    REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x208;
    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x410;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x694;
    REG_BG0CNT &= ~3;
    REG_BG1CNT = (REG_BG1CNT & ~3) | 1;
    REG_BG2CNT = (REG_BG2CNT & ~3) | 2;
    REG_BG3CNT = (REG_BG3CNT & ~3) | 3;

    func_0201bafc(&data_ov015_0226ba6c);
    data_ov015_0226ba6c.file = func_02006d98(data_ov015_0226a394, 4);
    data_ov015_0226ba6c.layer = 2;
    data_ov015_0226ba6c.unk18_0 = 0;
    data_ov015_0226ba6c.unk18_7 = 0;
    data_ov015_0226ba6c.map = 0;
    data_ov015_0226ba6c.tileOffset = 0x20;
    data_ov015_0226ba6c.paletteOffset = 0;
    data_ov015_0226ba6c.unk14_4 = 0;
    GraphicsLoad_Run(&data_ov015_0226ba6c);
    func_02006d70(data_ov015_0226ba6c.file);

    func_0201bafc(&data_ov015_0226ba6c);
    if (data_02096fa8.unk4_0 == 0) {
        data_ov015_0226ba6c.file = func_02006d98(data_ov015_0226a3ac, 4);
    } else {
        data_ov015_0226ba6c.file = func_02006d98(data_ov015_0226a3c8, 4);
    }
    data_ov015_0226ba6c.layer = 3;
    data_ov015_0226ba6c.unk18_0 = 0;
    data_ov015_0226ba6c.unk18_7 = 0;
    data_ov015_0226ba6c.map = 0;
    data_ov015_0226ba6c.tileOffset = 0;
    data_ov015_0226ba6c.unk14_4 = 1;
    data_ov015_0226ba6c.unk18_14 = 3;
    GraphicsLoad_Run(&data_ov015_0226ba6c);
    func_02006d70(data_ov015_0226ba6c.file);
    Ov000_ShowPlanes(0, 0x1f);

    REG_BG0CNT_SUB = (REG_BG0CNT_SUB & 0x43) | 0x2104;
    REG_BG1CNT_SUB = (REG_BG1CNT_SUB & 0x43) | 0x2004;
    REG_BG2CNT_SUB = (REG_BG2CNT_SUB & 0x43) | 0x8488;
    REG_BG3CNT_SUB = (REG_BG3CNT_SUB & 0x43) | 0x4694;
    REG_BG0CNT_SUB &= ~3;
    REG_BG1CNT_SUB = (REG_BG1CNT_SUB & ~3) | 1;
    REG_BG2CNT_SUB = (REG_BG2CNT_SUB & ~3) | 2;
    REG_BG3CNT_SUB = (REG_BG3CNT_SUB & ~3) | 3;
    func_ov015_022681ec(7, 0, 0x200, 0, 0xff, 0);
    func_ov015_022681ec(8, 0, 0x400, 0, 0xff, 0);
    func_ov000_021b7c9c(1, 4, 8);
    func_ov000_021b7ce8(1, 8, 0x24);
    func_ov000_021b7c58(1, 0, 0x10);
    REG_BG2CNT_SUB = (REG_BG2CNT_SUB & ~3) | 3;
    REG_BG3CNT_SUB = (REG_BG3CNT_SUB & ~3) | 2;

    func_0201bafc(&data_ov015_0226ba48);
    if (data_02096fa8.unk4_0 == 0) {
        data_ov015_0226ba48.file = func_02006d98(data_ov015_0226a3e4, 4);
    } else {
        data_ov015_0226ba48.file = func_02006d98(data_ov015_0226a400, 4);
    }
    data_ov015_0226ba48.layer = 6;
    data_ov015_0226ba48.unk18_0 = 0;
    data_ov015_0226ba48.unk18_7 = 0;
    data_ov015_0226ba48.map = 0;
    data_ov015_0226ba48.tileOffset = 0xd20;
    data_ov015_0226ba48.paletteOffset = 0;
    data_ov015_0226ba48.unk14_4 = 0;
    GraphicsLoad_Run(&data_ov015_0226ba48);
    func_0201b798(data_ov015_0226ba48.file);
    func_02006d70(data_ov015_0226ba48.file);
    Ov000_ShowPlanes(1, 0x1f);

    {
        u16 *palette = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, 0x20, 4);

        if (palette != 0) {
            func_02007564(palette, 0);
        }
        Palette_MakeGradient(palette, 0x24e5, 0x6f7b);
        DC_StoreRange(palette, 0x20);
        GX_LoadBGPltt(palette, 0x1e0, 0x20);
        GXS_LoadBGPltt(palette, 0x1e0, 0x20);
        func_02007320(palette);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, palette);
    }
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov015_0226a41c, 4);
        load.layer = 5;
        load.map = load.tileOffset = -1;
        load.paletteOffset = 0x1c0;
        load.unk14_4 = 0;
        load.unk18_14 = 0;
        load.unk18_7 = 0x19;
        GraphicsLoad_Run(&load);
        load.layer = 0;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }
    {
        GraphicsLoadRequest load;

        func_0201bafc(&load);
        load.file = func_02006d98(data_ov015_0226a43c, 4);
        load.layer = 5;
        load.map = load.tileOffset = -1;
        load.paletteOffset = 0x1a0;
        load.unk14_4 = 0;
        load.unk18_14 = 0;
        load.unk18_7 = 0x19;
        GraphicsLoad_Run(&load);
        func_02006d70(load.file);
    }

    func_ov015_02268cfc();
    func_ov015_02268328(1);
    {
        Portrait *portrait = &work->unk4d0;

        func_ov000_021c1af0(portrait);
        portrait->pictureOffset = 0;
        portrait->paletteOffset = 0;
        portrait->extendedPalette = 1;
        portrait->layer = 9;
        portrait->priority = 0;
        Ov000_SetPortraitPosition(portrait, -0x100000, 0);
    }
    work->unkbd0 = -16;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, work->unkbd0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, work->unkbd0);
    G2x_SetPlaneBrightness(REG_BLDCNT, 0x3f, 0);
    G2x_SetPlaneBrightness(REG_DB_BLDCNT, 0x3f, 0);
    REG_DISPCNT_SUB |= 0x10000;
    GX_DispOn();
    return 1;
}
