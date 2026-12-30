#include "../game/ov020_effect.h"
#include "../game/ov020_queue.h"

int Ov020_ResolveSelfDestructButton(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    Ov020_QueueSetLifePoints(self->player, 0);
    Ov020_QueueSetLifePoints(1 - self->player, 0);
    return 0;
}
