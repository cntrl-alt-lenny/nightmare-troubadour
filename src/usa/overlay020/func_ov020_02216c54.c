#include "../game/ov020_chain_state.h"

extern int Card_HasSameName(int first, int second);

int func_ov020_02216c54(int card) {
    int i;

    for (i = 0; i < gOv020_Chain.materialCount; i++) {
        if (Card_HasSameName(card, gOv020_Chain.materialCodes[i])) {
            return 1;
        }
    }
    return 0;
}
