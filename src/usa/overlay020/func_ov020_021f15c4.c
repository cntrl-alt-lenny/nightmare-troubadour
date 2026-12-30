#include "../game/ov020_effect.h"
#include "../game/ov020_list_actions.h"

int func_ov020_021f15c4(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int filter = Ov020_GetCardListArgument(effect);

    return Ov020_CountListableCards(effect->player, effect->id, filter) != 0;
}
