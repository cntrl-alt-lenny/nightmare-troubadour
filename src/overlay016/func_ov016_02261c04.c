typedef unsigned int u32;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;
extern u32 func_02034edc(u32 count);
extern void func_02034e70(u32 size, u32 sizeFor4x4, void *work, u32 workSize, int e);
extern u32 func_020350d0(u32 count);
extern void func_02035074(u32 size, void *work, u32 workSize, int d);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *arg0, int arg1);

void func_ov016_02261c04(void) {
    void *plttWork;
    u32 plttSize;
    void *texWork;
    u32 texSize;

    texSize = func_02034edc(0x32);
    texWork = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, texSize, -4);
    if (texWork != 0) {
        func_02007564(texWork, 0);
    }
    func_02034e70(0x40000, 0x1c000, texWork, texSize, 1);

    plttSize = func_020350d0(0x32);
    plttWork = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, plttSize, -4);
    if (plttWork != 0) {
        func_02007564(plttWork, 0);
    }
    func_02035074(0x10000, plttWork, plttSize, 1);
}
