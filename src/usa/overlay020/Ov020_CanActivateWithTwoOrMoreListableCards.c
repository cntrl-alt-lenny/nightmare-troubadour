#include "../game/ov020_effect.h"
#include "../game/ov020_list_actions.h"

int Ov020_CanActivateWithTwoOrMoreListableCards(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_CountListableCards(effect->player, effect->id, 0) >= 2;
}
