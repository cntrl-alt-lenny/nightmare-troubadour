#include "../game/ov020_effect.h"
#include "../game/ov020_slot_effects.h"

/* Ov020_ResolveTimidity: clone of Ov020_ResolveColdWave.
 */

int Ov020_ResolveTimidity(Ov020Effect *p, Ov020Effect *unusedPrevious) {
    Ov020_QueueAddPlayerEffect(0, p->id, 0x11, 0);
    return 0;
}
