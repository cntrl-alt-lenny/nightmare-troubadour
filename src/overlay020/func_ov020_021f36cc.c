#include "game/ov020_effect.h"
#include "game/ov020_list_actions.h"

int func_ov020_021f36cc(Ov020Effect *effect, int unused) {
    int filter = func_ov020_0221e0b8(effect);

    return Ov020_CountListableCards(effect->player, effect->id, filter) != 0;
}
