#include "../game/ov020_effect.h"
#include "../game/ov020_display_commands.h"
#include "../game/ov020_queue.h"

/* Ov020_ResolveTheEyeOfTruth: 2-helper sequence; return 0.
 *
 *   helper1(1-bit0, 1); helper2(60); return 0
 */

int Ov020_ResolveTheEyeOfTruth(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    Ov020_QueueSetHandOpen(1 - self->player, 1);
    Ov020_QueueWait(60);
    return 0;
}
