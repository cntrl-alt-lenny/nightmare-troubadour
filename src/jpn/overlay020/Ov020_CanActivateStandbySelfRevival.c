#include "../game/ov020_activation_summon.h"
#include "../game/ov020_card_search.h"

int Ov020_CanActivateStandbySelfRevival(Ov020Effect *effect, Ov020Effect *context) {
    if (effect->event == 2) {
        if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
            return 0;
        }
        return Ov020_FindInGrave(effect->player, effect->copy) >= 0;
    }
    return 0;
}
