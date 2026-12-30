#include "../game/ov020_shared.h"

extern Ov020FusionRecipe *func_ov020_02216e04(int key);

int func_ov020_02216d44(int fusionId, int card) {
    Ov020FusionRecipe *recipe = func_ov020_02216e04(fusionId);

    if (recipe == 0) {
        return 0;
    }
    if (recipe->materials[0] == card) {
        return 1;
    }
    if (recipe->materials[1] == card) {
        return 1;
    }
    /* The original compares the second material twice, never the third. */
    return recipe->materials[1] == card;
}
