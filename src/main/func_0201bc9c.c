#include "game/animation_bank.h"
#include "game/main_shared.h"
#include "game/scene2d.h"

extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *p);

void func_0201bc9c(AnimationBank *animations, CellAnimation **sprites, void **loaded) {
    int i;

    for (i = 0; i < animations->count; i++) {
        void *sprite = sprites[i];
        func_02007320(sprite);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, sprite);
    }
    for (i = 0; i < 2; i++) {
        void *block = loaded[i];
        func_02007320(block);
        NNS_FndFreeToExpHeap(data_02096f64.unk2c, block);
    }
}
