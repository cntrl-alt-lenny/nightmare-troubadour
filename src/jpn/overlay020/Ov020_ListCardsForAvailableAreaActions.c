#include "../game/ov020_list.h"

extern int func_ov020_02229a38(void);
extern int func_ov020_02229a18(int index);
extern int func_ov020_02229a28(int index);
extern int func_ov020_022299bc(int player, int card);

/* The second parameter is not used. */
void Ov020_ListCardsForAvailableAreaActions(int player, int unused, int area) {
    int ids[17];
    int count = 0;
    int i;

    for (i = 0; i < func_ov020_02229a38(); i++) {
        if (area == func_ov020_02229a18(i)) {
            int id = func_ov020_02229a28(i);

            if (func_ov020_022299bc(player, id) != 0) {
                ids[count++] = id;
            }
        }
    }

    gOv020_CardList.count = 0;
    for (i = 0; i < count; i++) {
        Ov020CardWord card = {0};

        card.id = ids[i];
        card.player = player;
        gOv020_CardList.cards[gOv020_CardList.count] = card;
        gOv020_CardList.areaAndOrder[gOv020_CardList.count] = 0;
        gOv020_CardList.count += gOv020_CardList.count < 0x7f ? 1 : 0;
    }
}
