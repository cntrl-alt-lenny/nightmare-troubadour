#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_FindInGrave(int player, int idx);

int Ov020_CanActivateBattleLossOrStandbyRevival(Ov020Effect *effect, Ov020Effect *context) {
    if (effect->event == 0x16) {
        return gOv020_Duel.players[effect->player & 1].lifePoints > 1000;
    }
    if (effect->event == 2) {
        if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
            return 0;
        }
        return Ov020_FindInGrave(effect->player, effect->copy) >= 0;
    }
    return 0;
}
