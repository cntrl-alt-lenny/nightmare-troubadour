#include "../game/ov020_effect.h"
#include "../game/ov020_card_search.h"

int Ov020_CanActivateWithMonsterInHand(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_CountMonstersInHand(effect->player) > 0;
}
