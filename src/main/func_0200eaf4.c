typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

int func_0200eaf4(void *block) {
    if (block == 0) {
        return 0;
    }
    func_02007320(block);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
    return 1;
}
