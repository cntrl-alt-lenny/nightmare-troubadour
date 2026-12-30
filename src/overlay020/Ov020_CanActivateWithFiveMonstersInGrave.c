#include "game/ov020_effect_steps.h"
#include "game/ov020_card_search.h"

int Ov020_CanActivateWithFiveMonstersInGrave(Ov020Effect *effect) {
    if (Ov020_CountMonstersInGrave(effect->player) < 5) {
        return 0;
    }
    return Ov020_CountListableCards(effect->player, effect->id, 0) != 0;
}
