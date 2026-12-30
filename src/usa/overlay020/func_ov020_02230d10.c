#include "../game/ov020_battle.h"
#include "../game/ov020_duel.h"

extern int Ov020_CanAttackMonster(int player, int slot, int other, int otherSlot, int arg4);

void func_ov020_02230d10(AttackSnapshot *snapshot) {
    int slot;

    snapshot->attackerCopy = Ov020_GetSlot(gOv020_Battle.player, gOv020_Battle.slot)->card.player +
            (Ov020_GetSlot(gOv020_Battle.player, gOv020_Battle.slot)->card.index << 1);
    snapshot->attackerCount = data_ov020_0227fc14[snapshot->attackerCopy].count;

    for (slot = 0; slot < 5; slot++) {
        int copy = Ov020_GetSlot(gOv020_Battle.other, slot)->card.player +
                (Ov020_GetSlot(gOv020_Battle.other, slot)->card.index << 1);

        snapshot->targetCopy[slot] = copy;
        snapshot->targetCount[slot] = data_ov020_0227fc14[copy].count;
        snapshot->canAttack[slot] = Ov020_CanAttackMonster(gOv020_Battle.player, gOv020_Battle.slot,
                gOv020_Battle.other, slot, 0);
    }
}
