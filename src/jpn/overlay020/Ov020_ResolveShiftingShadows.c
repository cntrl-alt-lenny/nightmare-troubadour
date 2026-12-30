#include "../game/ov020_effect.h"
#include "../game/ov020_queue_moves.h"

/* Shuffles the five monster zones of the player; 31 is one bit for each zone. */

int Ov020_ResolveShiftingShadows(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    func_ov020_021d21ec(self->player, 31);
    return 0;
}
