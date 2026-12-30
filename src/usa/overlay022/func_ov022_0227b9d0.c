#include "../game/main_shared.h"
#include "../game/ov022_shared.h"
#include "game/deck_cards.h"

extern int func_02011f58(const DeckCards *deck);
extern void *func_02012a7c(int index);
extern int func_02012960(DeckCards *deck, const char *path);

int func_ov022_0227b9d0(int row) {
    Ov022_02267e44 *scene = &data_ov022_0227ed84;
    DeckCards deck;

    if (row < 2) {
        return 100;
    }
    row -= 2;
    if (row < scene->unk204) {
        return func_02011f58(&scene->unk208[row].deck);
    }
    if (row - scene->unk204 < scene->unk1108) {
        func_02012960(&deck, func_02012a7c(scene->unk110c[row - scene->unk204]));
        return func_02011f58(&deck);
    }
    return 100;
}
