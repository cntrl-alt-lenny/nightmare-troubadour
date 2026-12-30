#include "../game/ov020_effect.h"
#include "../game/ov020_activation_summon.h"
#include "../game/ov020_field_counts.h"

int Ov020_CanActivateMonsterReborn(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_CountActiveCards(0x12FB) > 0) {
        return 0;
    }
    return Ov020_CanActivateSpecialSummonFromList(effect, previous);
}
