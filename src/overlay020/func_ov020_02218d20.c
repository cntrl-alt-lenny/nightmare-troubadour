#include "game/ov020_chain_state.h"

extern int data_ov020_02280818[];
extern int Card_HasSameName(int first, int second);

void func_ov020_02218d20(int card) {
    int i;

    for (i = 0; i < gOv020_Chain.materialCount; i++) {
        if (Card_HasSameName(card, gOv020_Chain.materialCodes[i])) {
            data_ov020_02280818[i] = 0;
            return;
        }
    }
}
