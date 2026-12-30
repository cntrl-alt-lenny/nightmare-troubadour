#include "../game/ov020_chain_state.h"

extern int data_ov020_0227e198[];
extern int Card_HasSameName(int first, int second);

void func_ov020_02216930(int card) {
    int i;

    for (i = 0; i < gOv020_Chain.materialCount; i++) {
        if (Card_HasSameName(card, gOv020_Chain.materialCodes[i])) {
            data_ov020_0227e198[i] = 0;
            return;
        }
    }
}
