#include "../game/ov020_player.h"

extern int Card_IsToon(int id);

int func_ov020_021c0ef0(int player) {
    int slot;

    for (slot = 0; slot < 5; slot++) {
        int id = Ov020_GetSlot(player, slot)->card.id;
        if (id != 0 && Ov020_GetSlot(player, slot)->faceUp != 0 && Card_IsToon(id) != 0) {
            return 1;
        }
    }
    return 0;
}
