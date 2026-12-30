#include "../game/ov020_player.h"

extern u32 Card_GetLevel(int id);
extern int Card_IsSpecialSummonOnly(int card);

int func_ov020_0224d738(int player, int slot) {
    int id = Ov020_GetSlot(player, slot)->card.id;

    if ((int)Card_GetLevel(id) > 4 || Card_IsSpecialSummonOnly(id) != 0) {
        return 1;
    }
    return 0;
}
