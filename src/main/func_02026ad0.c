#include "game/main_shared.h"

extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

static inline void FreeBlock(void *block) {
    func_02007320(block);
    NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
}

void func_02026ad0(void) {
    if (data_021ab294->offsets != 0) {
        FreeBlock(data_021ab294->offsets);
        data_021ab294->offsets = 0;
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
