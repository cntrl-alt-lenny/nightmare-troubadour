#include "../game/ov020_list_actions.h"
#include "../game/ov020_activation.h"

int Ov020_CanActivateWithTwoListableCards(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_CountListableCards(effect->player, effect->id, 0) >= 2;
}
