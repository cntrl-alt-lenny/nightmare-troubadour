#include "game/main_shared.h"
#include "game/deck_cards.h"
#include "game/ov000_shared.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern int func_ov000_021bc994(int id);
extern int func_ov000_021bcdf0(int id, int index);
extern u32 func_ov000_021bc8bc(int id, int index);

void func_ov000_021bd108(DeckCards *obj) {
    int i;
    int j;
    int card;
    int count;

    obj->sideCount = 0;
    for (i = 0; i < func_ov000_021bc994(4); i++) {
        card = func_ov000_021bcdf0(4, i);
        count = func_ov000_021bc8bc(4, i);
        for (j = 0; j < count; j++) {
            obj->side[obj->sideCount++] = card;
        }
    }
}
