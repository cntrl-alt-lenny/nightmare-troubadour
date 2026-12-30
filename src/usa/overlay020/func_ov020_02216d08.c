#include "../game/ov020_shared.h"

extern Ov020FusionRecipe *func_ov020_02216e04(int key);

int func_ov020_02216d08(int fusionId) {
    Ov020FusionRecipe *recipe = func_ov020_02216e04(fusionId);

    if (recipe == 0) {
        return 0;
    }
    if (recipe->materials[2] != 0) {
        return 3;
    }
    return 2;
}
