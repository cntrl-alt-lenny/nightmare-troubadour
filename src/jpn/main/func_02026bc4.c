#include "../game/card_data.h"
#include "../game/main_shared.h"
#include "../game/ov000_object.h"
#include <nnsys/fnd_heap.h>

extern void func_02007214(void *block);

static inline void FreeBlock(void *block) {
    func_02007214(block);
    NNS_FndFreeToExpHeap(data_02095644.unk2c, block);
}

void func_02026bc4(void) {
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
