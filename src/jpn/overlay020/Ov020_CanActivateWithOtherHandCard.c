#include "../game/ov020_list_actions.h"
#include "../game/ov020_activation.h"

int Ov020_CanActivateWithOtherHandCard(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_CountHandExceptSource(effect, effect->player) > 0;
}
