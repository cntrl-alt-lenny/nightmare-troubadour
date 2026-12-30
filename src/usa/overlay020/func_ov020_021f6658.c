#include "../game/ov020_effect.h"

extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov020_CanSpecialSummon(int player);

int func_ov020_021f6658(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CountListableCards(1 - effect->player, effect->id, 0) != 0
        && Ov020_CountFreeMonsterZonesFor(effect, 1 - effect->player) > 0
        && Ov020_CanSpecialSummon(1 - effect->player) != 0) {
        return 1;
    }
    return 0;
}
