typedef struct {
    char pad0[0x18];
    int *gameOffsets;
    char *gameText;
    int *unk20;
    char *unk24;
    char *unk28;
} CardData;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} HeapInfo;

extern CardData *gCardData;
extern HeapInfo data_02096f64;

extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void func_02026f24(void) {
    int *offsets;
    char *text;

    offsets = gCardData->gameOffsets;
    if (offsets != 0) {
        func_02007320(offsets);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, offsets);
        gCardData->gameOffsets = 0;
    }
    text = gCardData->gameText;
    if (text != 0) {
        func_02007320(text);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, text);
        gCardData->gameText = 0;
    }
}
