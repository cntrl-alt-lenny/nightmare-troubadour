typedef struct {
    int unk0[64];
} Recipe;

extern int func_02007944(int slot, Recipe *recipe);
extern void Recipe_SetAvailable(int group, int index, int available);

int Save_EraseRecipe(int slot) {
    Recipe recipe = {0};
    int result = func_02007944(slot, &recipe);

    Recipe_SetAvailable(0, slot, 0);
    return result;
}
