#include "../game/ov020_effect.h"

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZonesFor(const void *unusedEffect, int player);

int Ov020_CanActivateOjamaTrio(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    return Ov020_CountFreeMonsterZonesFor(effect, 1 - effect->player) >= 3;
}
