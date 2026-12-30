#include "../game/ov020_shared.h"

extern Ov020FusionRecipe *func_ov020_02216e04(int key);

int func_ov020_02216d9c(int fusionId, int index) {
    Ov020FusionRecipe *recipe = func_ov020_02216e04(fusionId);

    if (recipe == 0) {
        return 0;
    }
    switch (index) {
    case 0:
        return recipe->materials[0];
    case 1:
        return recipe->materials[1];
    case 2:
        return recipe->materials[2];
    }
    return 0;
}
