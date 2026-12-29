#include "game/ov020_effect_steps.h"
#include "game/ov020_card_search.h"

int Ov020_CanActivateWithMonsterInHand(Ov020Effect *effect) {
    return Ov020_CountMonstersInHand(effect->player) > 0;
}
