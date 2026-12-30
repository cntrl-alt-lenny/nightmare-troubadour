#include "../game/ov020_effect.h"

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov020_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov020_IsZoneUsable(int player, int slot);

int Ov020_CanActivateTributeSelfToSpecialSummon(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int actingPlayer = effect->player ^ effect->swapPlayer;

    if (Ov020_CanSpecialSummon(actingPlayer) == 0) {
        return 0;
    }
    if (Ov020_CanTribute(actingPlayer, effect->player, effect->slot) == 0) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZonesFor(effect, actingPlayer) != 0 ||
            (effect->player == actingPlayer &&
            Ov020_IsZoneUsable(effect->player, effect->slot) != 0)) {
        return 1;
    }
    return 0;
}
