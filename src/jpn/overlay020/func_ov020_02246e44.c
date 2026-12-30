#include "../game/ov020_player.h"

extern int func_ov020_021c7cec(int player);
extern int Card_GetFlipKind(int id);
extern int func_ov020_021c05a8(int player, int slot);

void func_ov020_02246e44(int player) {
    int i;
    u16 id;

    for (i = 0; i < 5; i++) {
        id = Ov020_GetSlot(player, i)->card.id;
        if (id == 0) {
            continue;
        }
        if (Ov020_GetSlot(player, i)->faceUp == 0) {
            if (func_ov020_021c7cec(player) == 0) {
                continue;
            }
        }
        if (Ov020_GetSlot(player, i)->faceUp == 0) {
            if (Card_GetFlipKind(id) != 0) {
                continue;
            }
        }
        if (Ov020_GetSlot(player, i)->battlePosition == 0) {
            continue;
        }
        if (func_ov020_021c05a8(player, i) != 0) {
            Ov020_GetSlot(player, i)->battlePosition = 0;
            Ov020_GetSlot(player, i)->faceUp = 1;
        }
    }
}
