#include "../game/ov020_effect.h"
#include "../game/ov020_slot_effects.h"

int Ov020_ResolveHieroglyphLithograph(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    Ov020_QueueAddPlayerEffect(self->player, self->id, 5, 0);
    return 0;
}
