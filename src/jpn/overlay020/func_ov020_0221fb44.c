#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_summon_rules.h"

extern int func_ov020_021c4a60(int player, int slot);

int func_ov020_0221fb44(int player) {
    int i;
    int j;
    int total = 0;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            if (Ov020_CanTribute(player, i, j) && !Ov020_IsUnaffectedBySpell(i, j, 0) &&
                (player == i || Ov020_GetSlot(i, j)->faceUp != 0)) {
                total += func_ov020_021c4a60(i, j);
            }
        }
    }
    return total;
}
