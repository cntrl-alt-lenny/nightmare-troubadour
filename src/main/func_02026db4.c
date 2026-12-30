#include "game/ov000_object.h"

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
extern void func_02007320(Ov000TextureNode *p);
extern void NNS_FndFreeToExpHeap(char *o, void *p);

static inline void FreeBlock(void *block) {
    func_02007320(block);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
}

void func_02026db4(void) {
    if (gCardData->unk20 != 0) {
        FreeBlock(gCardData->unk20);
        gCardData->unk20 = 0;
    }
    if (gCardData->unk24 != 0) {
        FreeBlock(gCardData->unk24);
        gCardData->unk24 = 0;
    }
    if (gCardData->unk28 != 0) {
        FreeBlock(gCardData->unk28);
        gCardData->unk28 = 0;
    }
}
