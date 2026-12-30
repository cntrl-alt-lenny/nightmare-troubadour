#include "../game/card_data.h"
#include "../game/main_shared.h"

extern void func_02007214(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

static inline void FreeBlock(void *block) {
    func_02007214(block);
    NNS_FndFreeToExpHeap(data_02095644.unk2c, block);
}

void func_020279e4(void) {
    if (gCardData->cards != 0) {
        FreeBlock(gCardData->cards);
        gCardData->cards = 0;
    }
    if (gCardData->indices != 0) {
        FreeBlock(gCardData->indices);
        gCardData->indices = 0;
    }
    if (gCardData->offsets != 0) {
        FreeBlock(gCardData->offsets);
        gCardData->offsets = 0;
    }
    if (gCardData->names != 0) {
        FreeBlock(gCardData->names);
        gCardData->names = 0;
    }
    if (gCardData->sortOrder != 0) {
        FreeBlock(gCardData->sortOrder);
        gCardData->sortOrder = 0;
    }
    if (gCardData->dialogOffsets != 0) {
        FreeBlock(gCardData->dialogOffsets);
        gCardData->dialogOffsets = 0;
    }
    if (gCardData->dialog != 0) {
        FreeBlock(gCardData->dialog);
        gCardData->dialog = 0;
    }
}
