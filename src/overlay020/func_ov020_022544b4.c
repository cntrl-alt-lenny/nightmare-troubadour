#include "game/ov020_effect.h"
#include "game/ov020_player.h"

/* context is unused here, but func_ov020_02254480 passes it on. */
int func_ov020_022544b4(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_GetSlot(effect->player, 10)->card.id == 0;
}
