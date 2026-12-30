typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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
    int unk0;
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
    u8 pad0[0x70];
    RenderObj unk70[32];
    void *unkAF0[32];
    Unk021b8dec *unkB70[64];
    G3dResFile *unkC70[11];
    Unk021b8f88 unkC9C[64];
    int unkE9C;
    u8 padEA0[0x5f4];
    u32 unk1494_0 : 5;
    u32 unk1494_5 : 8;
    u32 unk1494_13 : 5;
    u32 unk1494_18 : 14;
    u8 unk1498;
} Ov015Work;

typedef struct {
    u8 pad0[0x494];
    u32 unk494_0 : 5;
    u32 unk494_5 : 27;
} Ov015State;

typedef struct {
    const char *unk0[2];
    const char *unk8[3];
    const char *unk14[3];
    const char *unk20[3];
    int unk2C[32];
    int unkAC[32];
    int unk12C[32];
    int unk1AC;
} UnkEntry;

extern Ov015State data_ov015_0226b4a8;
extern UnkEntry data_ov015_02269924[];
extern Ov015Work data_ov015_0226a4a8;
extern int func_ov015_02262474(void);
extern void *func_ov000_021b8ff8(const char *path);
extern unsigned char func_ov000_021b8f6c(G3dResFile *file);
extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern void func_020373f4(RenderObj *obj, void *model);
extern void func_ov000_021b9c68(void *dest);
extern int func_ov000_021b8e24(Unk021b8e24 *arg0);
extern void DC_StoreAll(void);
extern void func_ov015_022638ec(void);

static inline void *GetDictData(const G3dDict *dict, u32 index) {
    G3dDictEntryHeader *header = (G3dDictEntryHeader *)((u8 *)dict + dict->ofsEntry);

    return header->data + header->sizeUnit * index;
}

static inline void *GetModel(G3dMdlSet *set, u32 index) {
    return (u8 *)set + *(u32 *)GetDictData(&set->dict, index);
}

int func_ov015_0226212c(void) {
    Ov015Work *work;
    UnkEntry *entry;
    u32 i;
    int total;
    int j;
    G3dResFile *file;
    int count;
    int objCount;

    entry = &data_ov015_02269924[data_ov015_0226b4a8.unk494_0];
    work = &data_ov015_0226a4a8;
    func_ov015_02262474();
    total = 0;
    for (i = 0; i < 2; i++) {
        file = func_ov000_021b8ff8(entry->unk0[i]);
        count = func_ov000_021b8f6c(file);
        work->unkC70[i] = file;
        for (j = total; j < count + total; j++) {
            work->unkAF0[j] = GetModel(NNS_G3dGetMdlSet(file), j - total);
            func_020373f4(&work->unk70[j], work->unkAF0[j]);
        }
        total += count;
    }
    work->unk1494_5 = (u8)total;
    work->unk1494_13 = total;

    objCount = 0;
    total = 0;
    for (i = 0; i < 3; i++) {
        if (entry->unk8[i] != 0) {
            Unk021b8e24 params;

            func_ov000_021b9c68(&params);
            params.unk0 = entry->unk8[i];
            params.unk4 = &work->unkC70[i + 2];
            params.unk8 = work->unkAF0;
            params.unkc = &work->unkB70[objCount];
            params.unk10 = work->unk70;
            params.unk18 = &entry->unk2C[total];
            params.unk20 = &work->unkC9C[objCount];
            if (i == 2) {
                params.unk1c_0 = 1;
            }
            count = func_ov000_021b8e24(&params);
            objCount += count;
            total += count;
        }
    }
    total = 0;
    for (i = 0; i < 3; i++) {
        if (entry->unk14[i] != 0) {
            Unk021b8e24 params;

            func_ov000_021b9c68(&params);
            params.unk0 = entry->unk14[i];
            params.unk4 = &work->unkC70[i + 5];
            params.unk8 = work->unkAF0;
            params.unkc = &work->unkB70[objCount];
            params.unk10 = work->unk70;
            params.unk18 = &entry->unkAC[total];
            params.unk20 = &work->unkC9C[objCount];
            if (i == 2) {
                params.unk1c_0 = 1;
            }
            count = func_ov000_021b8e24(&params);
            objCount += count;
            total += count;
        }
    }
    total = 0;
    for (i = 0; i < 3; i++) {
        if (entry->unk20[i] != 0) {
            Unk021b8e24 params;

            func_ov000_021b9c68(&params);
            params.unk0 = entry->unk20[i];
            params.unk4 = &work->unkC70[i + 8];
            params.unk8 = work->unkAF0;
            params.unkc = &work->unkB70[objCount];
            params.unk10 = work->unk70;
            params.unk18 = &entry->unk12C[total];
            params.unk20 = &work->unkC9C[objCount];
            count = func_ov000_021b8e24(&params);
            objCount += count;
            total += count;
        }
    }
    work->unkE9C = objCount;
    DC_StoreAll();
    func_ov015_022638ec();
    work->unk1498 = 0xff;
    return 1;
}
