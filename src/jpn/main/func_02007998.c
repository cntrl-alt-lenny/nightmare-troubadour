#include "../game/named_deck.h"
#include "../game/save.h"

extern void Recipe_DoNothing(void);
extern int func_02007a28(int index, NamedDeck *entry);
extern char *func_02012a1c(int index);
extern char *strcpy(char *dst, const char *src);
extern void *func_02012a34(int index);
extern int func_02012918(DeckCards *deck, const char *path);

int func_02007998(int group, int index, NamedDeck *recipe) {
    Recipe_DoNothing();
    switch (group) {
    case 0:
        return func_02007a28(index, recipe);
    case 1:
        recipe->language = gSave.language;
        strcpy(recipe->name, func_02012a1c(index));
        return func_02012918(&recipe->deck, func_02012a34(index));
    default:
        return 0;
    }
}
