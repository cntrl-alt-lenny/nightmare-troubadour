#include "../game/ov020_effect.h"
#include "../game/ov020_piles.h"

int Ov020_ResolveTheBistroButcher(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    Ov020_QueueEffectDraw(1 - self->player, 2);
    return 0;
}
