typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
} UnkStruct_021ab294;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern UnkStruct_021ab294 *data_021ab294;
extern HeapInfo data_02096f64;

extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

static inline void FreeBlock(void *block) {
    func_02007320(block);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
}

void func_02026ad0(void) {
    if (data_021ab294->unk0 != 0) {
        FreeBlock(data_021ab294->unk0);
        data_021ab294->unk0 = 0;
    }
    if (data_021ab294->unk4 != 0) {
        FreeBlock(data_021ab294->unk4);
        data_021ab294->unk4 = 0;
    }
    if (data_021ab294->unk8 != 0) {
        FreeBlock(data_021ab294->unk8);
        data_021ab294->unk8 = 0;
    }
}
