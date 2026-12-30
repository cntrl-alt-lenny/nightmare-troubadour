#include "game/ov020_battle.h"

extern int Ov020_GetSlotAttack(int player, int slot);
extern void Ov020_ComputeCardStats(int player, int slot, int *stats);

int func_ov020_0224fa80(int player, int slot) {
    int stats[6];
    int attack = Ov020_GetSlotAttack(gOv020_Battle.player, gOv020_Battle.slot);

    Ov020_ComputeCardStats(player, slot, stats);
    if (Ov020_GetSlot(player, slot)->battlePosition != 0) {
        int margin = stats[5] + 1 - attack;
        int otherCard;

        if (margin > 0) {
            margin = 0;
        }
        otherCard = Ov020_GetSlot(player, slot)->card.id != 0x139c;
        return otherCard + (margin + 1);
    }
    return (stats[4] - attack) * 2;
}
