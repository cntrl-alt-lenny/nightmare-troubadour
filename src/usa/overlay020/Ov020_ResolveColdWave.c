#include "../game/ov020_effect.h"
#include "../game/ov020_slot_effects.h"

/* Ov020_ResolveColdWave: clone of Ov020_ResolveReverseTrap with constant 0x11.
 */

int Ov020_ResolveColdWave(Ov020Effect *p, Ov020Effect *unusedPrevious) {
    Ov020_QueueAddPlayerEffect(0, p->id, 0x11, 0);
    return 0;
}
