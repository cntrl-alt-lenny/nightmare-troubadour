#include "game/ov020_shared.h"

extern Ov020FusionRecipe data_ov020_0227de44[];

Ov020FusionRecipe *func_ov020_02218f38(int key) {
    unsigned int i;

    for (i = 0; i < 0x44; i++) {
        if (data_ov020_0227de44[i].id == key) {
            return &data_ov020_0227de44[i];
        }
    }
    return 0;
}
