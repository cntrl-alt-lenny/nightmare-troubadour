#include "../game/ov020_chain_state.h"

extern int func_ov020_02216d9c(int fusionId, int index);

void func_ov020_02216cb0(void) {
    int i;

    for (i = 0; i < gOv020_Chain.materialCount; i++) {
        gOv020_Chain.materialCodes[i] = func_ov020_02216d9c(gOv020_Chain.fusionId, i);
    }
}
