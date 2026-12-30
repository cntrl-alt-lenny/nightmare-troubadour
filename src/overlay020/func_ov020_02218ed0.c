typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 materials[3];
} FusionRecipe;

extern FusionRecipe *func_ov020_02218f38(int key);

int func_ov020_02218ed0(int fusionId, int index) {
    FusionRecipe *recipe = func_ov020_02218f38(fusionId);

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
