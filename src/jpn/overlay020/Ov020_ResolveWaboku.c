#include "../game/ov020_effect.h"
#include "../game/ov020_queue.h"

typedef unsigned short u16;

int Ov020_ResolveWaboku(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    if (self->effectNegated) return 0;
    Ov020_QueueSetPlayerFlag(self->player, 0x16, 1);
    return 0;
}
