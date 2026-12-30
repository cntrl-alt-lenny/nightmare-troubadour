#include "../game/main_shared.h"
#include "../game/ov022_shared.h"
#include "game/deck_cards.h"

extern int func_02011f10(const DeckCards *deck);
extern void *func_02012a34(int index);
extern int func_02012918(DeckCards *deck, const char *path);

int func_ov022_022797cc(int row) {
    Ov022_02267e44 *scene = &data_ov022_0227cb84;
    DeckCards deck;

    if (row < 2) {
        return 100;
    }
    row -= 2;
    if (row < scene->unk204) {
        return func_02011f10(&scene->unk208[row].deck);
    }
    if (row - scene->unk204 < scene->unk1108) {
        func_02012918(&deck, func_02012a34(scene->unk110c[row - scene->unk204]));
        return func_02011f10(&deck);
    }
    return 100;
}
