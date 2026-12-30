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
    void *unk4;
    void *unk8;
    G3dModel *unkC;
    RenderObj unk10;
} Unk_ov021_0225f894;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern const char data_ov022_02267b28[];
extern const char data_ov022_02267b34[];
extern HeapInfo data_02096f64;

extern void func_ov022_0225f320(Unk_ov021_0225f894 *arg0);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern void *func_ov000_021b8ff8(const char *path);
extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern void func_020373f4(RenderObj *obj, void *model);
extern void G3d_SetAllCullModes(G3dModel *model, int cull);
extern void *func_02006d98(const char *path, int mode);
extern void *func_0203b0e4(void *file);
extern void *func_0203b100(void *set, int index);
extern int func_02037508(void *arg0, void *arg1);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *arg0, int arg1);
extern void func_0203745c(void *arg0, void *arg1, void *arg2, int arg3);
extern void func_02037224(void *obj, void *value);
extern void G3d_SetAllLightMasks(G3dModel *model, int lights);

static inline void *GetDictData(const G3dDict *dict, u32 index) {
    G3dDictEntryHeader *header = (G3dDictEntryHeader *)((u8 *)dict + dict->ofsEntry);

    return header->data + header->sizeUnit * index;
}

static inline void *GetModel(G3dMdlSet *set, u32 index) {
    return (u8 *)set + *(u32 *)GetDictData(&set->dict, index);
}

static inline void *AllocCleared(int size, int align) {
    void *p = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, size, align);

    if (p != 0) {
        func_02007564(p, 0);
    }
    return p;
}

void func_ov022_0225f214(Unk_ov021_0225f894 *arg0, const char *name) {
    char text[0x20];
    void *animation;

    func_ov022_0225f320(arg0);
    OS_SPrintf(text, data_ov022_02267b28, name);
    arg0->unk0 = func_ov000_021b8ff8(text);
    arg0->unkC = GetModel(NNS_G3dGetMdlSet(arg0->unk0), 0);
    func_020373f4(&arg0->unk10, arg0->unkC);
    G3d_SetAllCullModes(arg0->unkC, 3);
    OS_SPrintf(text, data_ov022_02267b34, name);
    arg0->unk4 = func_02006d98(text, 4);
    animation = func_0203b100(func_0203b0e4(arg0->unk4), 0);
    arg0->unk8 = AllocCleared(func_02037508(animation, arg0->unkC), 0x10);
    func_0203745c(arg0->unk8, animation, arg0->unkC, 0);
    func_02037224(&arg0->unk10, arg0->unk8);
    G3d_SetAllLightMasks(arg0->unkC, 3);
}
