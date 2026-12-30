typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 materials[3];
} FusionRecipe;

extern FusionRecipe *func_ov020_02218f38(int key);

int func_ov020_02218e3c(int fusionId) {
    FusionRecipe *recipe = func_ov020_02218f38(fusionId);

    if (recipe == 0) {
        return 0;
    }
    if (recipe->materials[2] != 0) {
        return 3;
    }
    return 2;
}
