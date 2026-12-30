typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;

extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void func_02006d70(void *arg0) {
    func_02007320(arg0);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, arg0);
}
