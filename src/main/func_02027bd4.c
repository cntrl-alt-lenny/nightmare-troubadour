typedef struct {
    int unk0;
    void *unk4;
    void *unk8;
    void *unkc;
    void *unk10;
    void *unk14;
    char pad18[0x14];
    void *unk2c;
    void *unk30;
    void *unk34;
    void *unk38;
} CardData;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern CardData *gCardData;
extern HeapInfo data_02096f64;

extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

static inline void FreeBlock(void *block) {
    func_02007320(block);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
}

void func_02027bd4(void) {
    if (gCardData->unk30 != 0) {
        FreeBlock(gCardData->unk30);
        gCardData->unk30 = 0;
    }
    if (gCardData->unk38 != 0) {
        FreeBlock(gCardData->unk38);
        gCardData->unk38 = 0;
    }
    if (gCardData->unk8 != 0) {
        FreeBlock(gCardData->unk8);
        gCardData->unk8 = 0;
    }
    if (gCardData->unk4 != 0) {
        FreeBlock(gCardData->unk4);
        gCardData->unk4 = 0;
    }
    if (gCardData->unkc != 0) {
        FreeBlock(gCardData->unkc);
        gCardData->unkc = 0;
    }
    if (gCardData->unk10 != 0) {
        FreeBlock(gCardData->unk10);
        gCardData->unk10 = 0;
    }
    if (gCardData->unk14 != 0) {
        FreeBlock(gCardData->unk14);
        gCardData->unk14 = 0;
    }
}
