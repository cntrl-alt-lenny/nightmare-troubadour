#include "../game/ov020_battle.h"

extern int func_ov020_021c23c8(int player, int cardId);
extern void Ov020_QueueShowActiveCardEffects(int player, u16 cardId);
extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);
extern int func_ov020_021c22b4(int cardId, int player, int slot);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);

int func_ov020_0222f358(int player) {
    int i;
    int tolls;
    int copies;
    int opponent = gOv020_Battle.other;

    if (gOv020_Battle.fieldCostHandled != 0) {
        return 1;
    }
    gOv020_Battle.fieldCostHandled = 1;
    if (Ov020_IsUnaffectedBySpell(player, gOv020_Battle.slot, 1) == 0) {
        copies = func_ov020_021c23c8(opponent, 0x131d);
        if (copies > 0) {
            Ov020_QueueShowActiveCardEffects(opponent, 0x131d);
            Ov020_SendDeckTopToGrave(player, copies, 1);
        }
    }
    tolls = func_ov020_021c22b4(0x1320, player, gOv020_Battle.slot);
    if (tolls > 0) {
        Ov020_QueueShowActiveCardEffects(-1, 0x1320);
        for (i = 0; i < tolls; i++) {
            Ov020_QueueLoseLifePointsAsCost(player, 500);
        }
    }
    return 1;
}
