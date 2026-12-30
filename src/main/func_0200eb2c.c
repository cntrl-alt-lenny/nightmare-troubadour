typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
    void *unkc;
    void *unk10;
    void *unk14;
    void *unk18;
} Object;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern HeapInfo data_02096f64;
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

static inline void FreeBlock(void *block) {
    if (block) {
        func_02007320(block);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
    }
}

int func_0200eb2c(Object *object) {
    if (!object) {
        return 0;
    }
    FreeBlock(object->unk0);
    FreeBlock(object->unk4);
    FreeBlock(object->unk8);
    FreeBlock(object->unkc);
    FreeBlock(object->unk10);
    FreeBlock(object->unk14);
    FreeBlock(object->unk18);
    return 1;
}
