#include "../game/main_shared.h"

extern void func_02007214(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

static inline void FreeBlock(void *block) {
    func_02007214(block);
    NNS_FndFreeToExpHeap(data_02095644.unk2c, block);
}

void func_020268e0(void) {
    if (data_021a98d4->offsets != 0) {
        FreeBlock(data_021a98d4->offsets);
        data_021a98d4->offsets = 0;
    }
    if (data_021a98d4->unk4 != 0) {
        FreeBlock(data_021a98d4->unk4);
        data_021a98d4->unk4 = 0;
    }
    if (data_021a98d4->unk8 != 0) {
        FreeBlock(data_021a98d4->unk8);
        data_021a98d4->unk8 = 0;
    }
}
