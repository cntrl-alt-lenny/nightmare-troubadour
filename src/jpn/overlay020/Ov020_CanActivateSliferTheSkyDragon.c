#include "../game/ov020_player.h"
#include "../game/ov020_slot_stats.h"

/* A monster was summoned to the other side, is face up and has at most 2000 DEF. */
int Ov020_CanActivateSliferTheSkyDragon(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int player = effect->player;
    Ov020SummonEvent *summon = &effect->detail.summon;

    if (summon->player == player) {
        return 0;
    }
    if (Ov020_GetSlot(summon->player, summon->slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_GetSlot(summon->player, summon->slot)->faceUp == 0) {
        return 0;
    }
    return Ov020_GetSlotDefense(summon->player, summon->slot) <= 2000;
}
