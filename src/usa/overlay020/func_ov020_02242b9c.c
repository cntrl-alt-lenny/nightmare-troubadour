#include "../game/ov020_player.h"

extern u32 Card_GetIcon(int id);

int func_ov020_02242b9c(int player, int id) {
    int slot;
    int empty;

    if (Card_GetIcon(id) == 2) {
        return id != Ov020_GetSlot(player, 10)->card.id;
    }
    empty = 0;
    for (slot = 5; slot < 10; slot++) {
        if (id == Ov020_GetSlot(player, slot)->card.id) {
            return 0;
        }
        if (Ov020_GetSlot(player, slot)->card.id == 0) {
            empty++;
        }
    }
    return empty > 1;
}
