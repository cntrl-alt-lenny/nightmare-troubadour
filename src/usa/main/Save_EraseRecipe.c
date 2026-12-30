#include "../game/save_io.h"
extern void Recipe_SetAvailable(int group, int index, int available);

int Save_EraseRecipe(int slot) {
    NamedDeck recipe = {0};
    int result = func_02007868(slot, &recipe);

    Recipe_SetAvailable(0, slot, 0);
    return result;
}
