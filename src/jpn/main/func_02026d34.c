#include "../game/card_data.h"
#include "../game/main_shared.h"

extern void func_02007214(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);

void func_02026d34(void) {
    int *offsets;
    char *text;

    offsets = gCardData->gameOffsets;
    if (offsets != 0) {
        func_02007214(offsets);
        NNS_FndFreeToExpHeap(data_02095644.unk2c, offsets);
        gCardData->gameOffsets = 0;
    }
    text = gCardData->gameText;
    if (text != 0) {
        func_02007214(text);
        NNS_FndFreeToExpHeap(data_02095644.unk2c, text);
        gCardData->gameText = 0;
    }
}
