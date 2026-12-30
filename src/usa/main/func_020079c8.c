#include "../game/named_deck.h"
#include "../game/save.h"

extern void Recipe_DoNothing(void);
extern int func_02007a58(int index, NamedDeck *entry);
extern char *func_02012a64(int index);
extern char *strcpy(char *dst, const char *src);
extern void *func_02012a7c(int index);
extern int func_02012960(DeckCards *deck, const char *path);

int func_020079c8(int group, int index, NamedDeck *recipe) {
    Recipe_DoNothing();
    switch (group) {
    case 0:
        return func_02007a58(index, recipe);
    case 1:
        recipe->language = gSave.language;
        strcpy(recipe->name, func_02012a64(index));
        return func_02012960(&recipe->deck, func_02012a7c(index));
    default:
        return 0;
    }
}
