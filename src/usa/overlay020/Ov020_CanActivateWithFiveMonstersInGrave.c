#include "../game/ov020_effect.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_card_search.h"

int Ov020_CanActivateWithFiveMonstersInGrave(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CountMonstersInGrave(effect->player) < 5) {
        return 0;
    }
    return Ov020_CountListableCards(effect->player, effect->id, 0) != 0;
}
