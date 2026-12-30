#include "../game/ov020_effect.h"
#include "../game/ov020_slot_effects.h"

int Ov020_ResolveFrozenSoul(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    Ov020_QueueAddPlayerEffect(1 - self->player, self->id, 5, 0);
    return 0;
}
