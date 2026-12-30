#include "game/ov020_chain_state.h"

extern int func_ov020_02218ed0(int fusionId, int index);

void func_ov020_02218de4(void) {
    int i;

    for (i = 0; i < gOv020_Chain.materialCount; i++) {
        gOv020_Chain.materialCodes[i] = func_ov020_02218ed0(gOv020_Chain.fusionId, i);
    }
}
