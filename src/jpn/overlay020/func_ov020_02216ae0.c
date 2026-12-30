#include "../game/ov020_shared.h"

extern Ov020FusionRecipe *func_ov020_02216b48(int key);

int func_ov020_02216ae0(int fusionId, int index) {
    Ov020FusionRecipe *recipe = func_ov020_02216b48(fusionId);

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
