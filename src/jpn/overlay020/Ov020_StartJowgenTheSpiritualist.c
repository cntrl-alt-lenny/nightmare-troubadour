#include "../game/ov020_effect.h"
#include "../game/ov020_request.h"

int Ov020_StartJowgenTheSpiritualist(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    Ov020_RequestRandomDiscard(self->player, 0, 1);
    return 1;
}
