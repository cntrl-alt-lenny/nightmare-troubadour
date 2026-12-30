typedef struct {
    char pad0[0x84];
    void *unk84;
    char pad88[4];
    void *unk8c;
    char pad90[0x300];
    void *unk390;
    char pad394[0x700];
    void *unka94;
    char pada98[0x2c4];
    void *unkd5c;
} Object;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);
extern int func_0200eb2c(Object *object);
extern int func_0200eaf4(void *block);
extern int func_0200e9dc(void *block);
extern int func_0200e8c4(void *block);
extern int func_0200e824(void *block);

int func_0200ec58(Object *object) {
    void *block;

    if (!object) {
        return 0;
    }
    block = object->unkd5c;
    if (block) {
        func_02007320(block);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
    }
    func_0200eb2c(object);
    func_0200eaf4(object->unk84);
    func_0200e9dc(object->unk390);
    func_0200e8c4(object->unk8c);
    func_0200e824(object->unka94);
    return 1;
}
