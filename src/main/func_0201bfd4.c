typedef struct {
    char pad0[0x54];
} CellAnimation;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;

extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *arg0, int arg1);

CellAnimation *func_0201bfd4(int count) {
    CellAnimation *animations = NNS_FndAllocFromExpHeapEx(data_02096f64.unk2c, count * sizeof(CellAnimation), 4);

    if (animations != 0) {
        func_02007564(animations, 0);
    }
    return animations;
}
