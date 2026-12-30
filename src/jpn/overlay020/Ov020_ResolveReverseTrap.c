#include "../game/ov020_effect.h"
#include "../game/ov020_slot_effects.h"

int Ov020_ResolveReverseTrap(Ov020Effect *p, Ov020Effect *unusedPrevious) {
    Ov020_QueueAddPlayerEffect(0, p->id, 1, 0);
    return 0;
}
