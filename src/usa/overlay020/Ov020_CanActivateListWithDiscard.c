#include "../game/ov020_list_actions.h"
#include "../game/ov020_activation.h"

int Ov020_CanActivateListWithDiscard(Ov020Effect *effect, Ov020Effect *context) {
    if (Ov020_CanActivateWithDiscardCost(effect, context) == 0) {
        return 0;
    }
    return Ov020_CountListableCards(effect->player, effect->id, 0) != 0;
}
