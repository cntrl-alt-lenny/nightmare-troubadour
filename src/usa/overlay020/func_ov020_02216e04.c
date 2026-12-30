#include "../game/ov020_shared.h"

Ov020FusionRecipe *func_ov020_02216e04(int key) {
    unsigned int i;

    for (i = 0; i < 0x44; i++) {
        if (data_ov020_0227baa0[i].id == key) {
            return &data_ov020_0227baa0[i];
        }
    }
    return 0;
}
