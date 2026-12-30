#include "../game/ov020_chain.h"
#include "../game/ov020_slot_effects.h"

/* Mark the player with this copy until the end of the turn. */
int Ov020_StartHelpoemer(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, effect->copy);
    return 1;
}
