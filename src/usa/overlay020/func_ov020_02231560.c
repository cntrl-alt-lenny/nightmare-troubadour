#include "../game/ov020_player_fields.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_CountMonsters(int player);
extern int Ov020_CountSpellsAndTraps(int a);
extern int Ov020_CountInHand(int player, int cardId);
extern int func_ov020_021c250c(int player, int cardId);

int func_ov020_02231560(int player) {
    int other;

    if (Ov020_SlotHasEffect(player, 11, 0x14ff) == 0) {
        return 0;
    }
    if (gOv020_HandCounts[player & 1].value != 0) {
        return 0;
    }
    if (Ov020_CountMonsters(player) != 0) {
        return 0;
    }
    if (Ov020_CountSpellsAndTraps(player) != 0) {
        return 0;
    }
    other = 1 - player;
    if (Ov020_CountInHand(other, 0x14ff) == 0 && func_ov020_021c250c(other, 0x14ff) == 0) {
        return 0;
    }
    return 1;
}
