typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 materials[3];
} FusionRecipe;

extern FusionRecipe *func_ov020_02218f38(int key);

int func_ov020_02218e78(int fusionId, int card) {
    FusionRecipe *recipe = func_ov020_02218f38(fusionId);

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
