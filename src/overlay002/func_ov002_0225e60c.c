typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;

#define REG_DISPCNT_SUB (*(volatile u32 *)0x04001000)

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
    void **unk8;
    Unk021b8dec **unkc;
    RenderObj *unk10;
    int unk14;
    int *unk18;
    u32 unk1c_0 : 1;
    Unk021b8f88 *unk20;
} Unk021b8e24;

typedef struct {
    RenderObj unk0[1];
    void *unk54[1];
    Unk021b8dec *unk58[2];
    G3dResFile *unk60[3];
    char pad6c[0x14];
    int unk80[1];
    int unk84[1];
    void *unk88[1];
    void *unk8c[1];
    char pad90[0x10];
    u32 unka0_0 : 4;
    u32 unka0_4 : 8;
    u32 unka0_12 : 8;
    u32 unka0_20 : 12;
    u8 unka4;
} Struct_ov002_02261ca4;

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
    char *unk0[1][4];
} FileNames;

typedef struct {
    char pad0[0xb64];
    int unkb64;
    int unkb68;
} Struct_02094160;

extern Struct_ov002_02261ca4 data_ov002_02261ca4;
extern Struct_ov002_0225edb4 data_ov002_0225edb4[];
extern LightVectors data_ov002_02261ba0;
extern FileNames data_ov002_02261b90;
extern const int data_ov002_0225ed94[1][2];
extern Struct_02094160 gSharedState;

extern void *func_ov000_021b8ff8(const char *path);
extern unsigned char func_ov000_021b8f6c(G3dResFile *file);
extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern void func_020373f4(RenderObj *obj, void *model);
extern void func_ov000_021b9c68(void *dest);
extern int func_ov000_021b8e24(Unk021b8e24 *arg0);
extern void NNS_G3dGlbLightVector(unsigned int a, int x, int y, int z);
extern void NNS_G3dGlbLightColor(unsigned int a, unsigned int b);
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_0201c2f8(void);
extern void func_0201bb2c(int *arg0, int *arg1, void *arg2, int arg3, int arg4, int arg5, char **arg6, int arg7, int arg8, void **arg9);
extern void func_ov002_0225eb94(void);
extern void GX_DispOn(void);
extern void func_0202d7fc(int a, int b, int c, int d);
extern void func_ov000_021b86fc(int arg0);

static inline void *GetDictData(const G3dDict *dict, u32 index) {
    G3dDictEntryHeader *header = (G3dDictEntryHeader *)((u8 *)dict + dict->ofsEntry);

    return header->data + header->sizeUnit * index;
}

static inline void *GetModel(G3dMdlSet *set, u32 index) {
    return (u8 *)set + *(u32 *)GetDictData(&set->dict, index);
}

int func_ov002_0225e60c(void) {
    Struct_ov002_02261ca4 *work;
    Struct_ov002_0225edb4 *entry;
    int total;
    int i;
    int j;
    G3dResFile *file;
    int count;
    int objCount;

    work = &data_ov002_02261ca4;
    entry = &data_ov002_0225edb4[work->unka0_0];
    total = 0;
    for (i = 0; i < sizeof(entry->unk0) / sizeof(entry->unk0[0]); i++) {
        file =func_ov000_021b8ff8(entry->unk0[i]);
        count = func_ov000_021b8f6c(file);
        work->unk60[i] = file;
        for (j = total; j < count + total; j++) {
            work->unk54[j] = GetModel(NNS_G3dGetMdlSet(file), j - total);
            func_020373f4(&work->unk0[j], work->unk54[j]);
        }
        total += count;
    }
    work->unka0_4 = (u8)total;
    work->unka0_12 = total;

    objCount = 0;
    total = 0;
    for (i = 0; i < sizeof(entry->unk4) / sizeof(entry->unk4[0]); i++) {
        Unk021b8e24 params;

        func_ov000_021b9c68(&params);
        params.unk0 = entry->unk4[i];
        params.unk4 = &work->unk60[i + 1];
        params.unk8 = work->unk54;
        params.unkc = &work->unk58[objCount];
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
        params.unk4 = &work->unk60[i + 2];
        params.unk8 = work->unk54;
        params.unkc = &work->unk58[objCount];
        params.unk10 = work->unk0;
        params.unk18 = &entry->unk1c[total];
        count = func_ov000_021b8e24(&params);
        objCount += count;
        total += count;
    }
    {
        LightVectors lights = data_ov002_02261ba0;

        NNS_G3dGlbLightVector(0, lights.unk0[0].x, lights.unk0[0].y, lights.unk0[0].z);
        NNS_G3dGlbLightVector(1, lights.unk0[1].x, lights.unk0[1].y, lights.unk0[1].z);
        NNS_G3dGlbLightVector(2, lights.unk0[2].x, lights.unk0[2].y, lights.unk0[2].z);
        NNS_G3dGlbLightVector(3, 0, -0x93d, -0x93d);
    }
    NNS_G3dGlbLightColor(0, 0x7fff);
    NNS_G3dGlbLightColor(1, 0x494e);
    NNS_G3dGlbLightColor(2, 0x7fff);
    NNS_G3dGlbLightColor(3, 0x7fff);
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x300010) | 0x200010;
    Layer_SetSpriteMapping(9, 2);
    {
        FileNames files = data_ov002_02261b90;

        for (i = 0; i < 1; i++) {
            func_0201c2f8();
            func_0201bb2c(&work->unk80[i], &work->unk84[i], &work->unk88[i], data_ov002_0225ed94[i][0], data_ov002_0225ed94[i][1], 2, files.unk0[i], 1, 0x200, &work->unk8c[i]);
        }
    }
    func_ov002_0225eb94();
    GX_DispOn();
    REG_DISPCNT_SUB |= 0x10000;
    gSharedState.unkb68 = gSharedState.unkb64;
    gSharedState.unkb64 = 0x2d;
    func_0202d7fc(0x2d, 1, 0, -1);
    func_ov000_021b86fc(4);
    return 1;
}
