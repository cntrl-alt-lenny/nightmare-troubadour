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

typedef struct G3dModel G3dModel;

typedef struct {
    char pad0[0x54];
} RenderObj;

typedef struct {
    G3dResFile *unk0;
    void *unk4[2];
    void *unkC[3];
    G3dModel *unk18;
    RenderObj unk1c;
} Unk_021c798c;

typedef struct {
    char *unk0;
    void **unk4;
    G3dModel **unk8;
    void **unkC;
    RenderObj *unk10;
    int unk14;
    int *unk18;
    char pad1c[8];
} Unk_021b8e24;

extern const char data_ov019_0225feec[];
extern const char data_ov019_0225fef8[];
extern const char data_ov019_0225ff04[];

extern void func_ov019_0225fb00(Unk_021c798c *arg0);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_ov000_021b8ff8(const char *path);
extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern void func_020373f4(RenderObj *obj, void *model);
extern void G3d_SetAllCullModes(G3dModel *model, int cull);
extern void func_ov000_021b9c68(Unk_021b8e24 *arg0);
extern int func_ov000_021b8e24(Unk_021b8e24 *arg0);
extern void G3d_SetAllLightMasks(G3dModel *model, int lights);

static inline void *GetDictData(const G3dDict *dict, u32 index) {
    G3dDictEntryHeader *header = (G3dDictEntryHeader *)((u8 *)dict + dict->ofsEntry);

    return header->data + header->sizeUnit * index;
}

static inline void *GetModel(G3dMdlSet *set, u32 index) {
    return (u8 *)set + *(u32 *)GetDictData(&set->dict, index);
}

void func_ov019_0225f9c8(Unk_021c798c *arg0, const char *name) {
    char text[0x20];

    func_ov019_0225fb00(arg0);
    OS_SPrintf(text, data_ov019_0225feec, name);
    arg0->unk0 = func_ov000_021b8ff8(text);
    arg0->unk18 = GetModel(NNS_G3dGetMdlSet(arg0->unk0), 0);
    func_020373f4(&arg0->unk1c, arg0->unk18);
    G3d_SetAllCullModes(arg0->unk18, 3);
    {
        int zero[2] = {0, 0};
        Unk_021b8e24 first;
        Unk_021b8e24 second;

        OS_SPrintf(text, data_ov019_0225fef8, name);
        func_ov000_021b9c68(&first);
        first.unk0 = text;
        first.unk4 = &arg0->unk4[0];
        first.unk8 = &arg0->unk18;
        first.unkC = &arg0->unkC[0];
        first.unk10 = &arg0->unk1c;
        first.unk18 = zero;
        func_ov000_021b8e24(&first);

        OS_SPrintf(text, data_ov019_0225ff04, name);
        func_ov000_021b9c68(&second);
        second.unk0 = text;
        second.unk4 = &arg0->unk4[1];
        second.unk8 = &arg0->unk18;
        second.unkC = &arg0->unkC[2];
        second.unk10 = &arg0->unk1c;
        second.unk18 = zero;
        func_ov000_021b8e24(&second);
    }
    G3d_SetAllLightMasks(arg0->unk18, 3);
}
