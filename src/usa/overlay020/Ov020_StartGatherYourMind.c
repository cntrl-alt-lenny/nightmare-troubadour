#include "../game/ov020_effect.h"
#include "../game/ov020_slot_effects.h"

int Ov020_StartGatherYourMind(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    Ov020_QueueAddPlayerEffect(self->player, self->id, 1, 0);
    return 1;
}
