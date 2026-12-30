typedef struct {
    unsigned int signature;
    unsigned int unk04, unk08;
    unsigned short headerSize;
    unsigned short blockCount;
} G3dResFile;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} Unk02096f64;

typedef struct {
    void *unk0;
    char pad4[8];
} Unk021b8dec;

typedef struct {
    char pad0[0x54];
} Unk02037224;

typedef struct {
    void *unk0;
    void *unk4;
} Unk021b8f88;

typedef struct {
    const char *unk0;
    G3dResFile **unk4;
    void **unk8;
    Unk021b8dec **unkc;
    Unk02037224 *unk10;
    int unk14;
    int *unk18;
    unsigned int unk1c_0 : 1;
    Unk021b8f88 *unk20;
} Unk021b8e24;

extern Unk02096f64 data_02096f64;
extern void *func_02006d98(const char *path, int mode);
extern unsigned char func_ov000_021b8f58(G3dResFile *file);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *arg0, int arg1);
extern void func_ov000_021b8dec(Unk021b8dec *arg0);
extern void *func_ov000_021b8f88(void *arg0, int arg1, void **arg2, void **arg3, int arg4);
extern void func_02037224(void *obj, void *value);

static inline void *AllocClear(int size) {
    void *block = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, size, 4);

    if (block != 0) {
        func_02007564(block, 0);
    }
    return block;
}

int func_ov000_021b8e24(Unk021b8e24 *arg0) {
    G3dResFile *file;
    int count;
    void **unk8;
    Unk02037224 *unk10;
    int unk14;
    int i;
    Unk021b8dec **objs;
    int *ids;
    Unk021b8f88 *out;

    *arg0->unk4 = func_02006d98(arg0->unk0, 4);
    file = *arg0->unk4;
    unk8 = arg0->unk8;
    objs = arg0->unkc;
    unk10 = arg0->unk10;
    unk14 = arg0->unk14;
    ids = arg0->unk18;
    out = arg0->unk20;
    count = func_ov000_021b8f58(file);
    for (i = 0; i < count; i++) {
        void *res;

        *objs = AllocClear(sizeof(Unk021b8dec));
        func_ov000_021b8dec(*objs);
        res = func_ov000_021b8f88(file, i, &unk8[*ids], (void **)*objs, unk14);
        if (arg0->unk1c_0 == 0) {
            func_02037224(&unk10[*ids], (*objs)->unk0);
        }
        if (arg0->unk20 != 0) {
            out->unk0 = *objs;
            out->unk4 = res;
            out++;
        }
        objs++;
        ids++;
    }
    return count;
}
