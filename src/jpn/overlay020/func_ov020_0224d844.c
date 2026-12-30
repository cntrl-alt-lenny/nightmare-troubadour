#include "../game/ov020_player.h"

extern int Card_IsToken(int id);

int func_ov020_0224d844(int player, int slot) {
    int id = Ov020_GetSlot(player, slot)->card.id;

    if (id == 0x118a || Card_IsToken(id) != 0) {
        return 1;
    }
    return 0;
}
