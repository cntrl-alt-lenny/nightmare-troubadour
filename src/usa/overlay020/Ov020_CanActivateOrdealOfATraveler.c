#include "../game/ov020_effect.h"
#include "../game/ov020_activation.h"
#include "../game/ov020_list_actions.h"

int Ov020_CanActivateOrdealOfATraveler(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_CountHandExceptSource(effect, effect->player) == 0) {
        return 0;
    }
    return Ov020_CanActivateOnOpposingAttack(effect, previous);
}
