#include "../game/ov020_field.h"
#include "../game/ov020_recheck.h"

int Ov020_ResolveProhibition(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    if (self->effectNegated) {
        return 0;
    }
    if (self->copy != COPY(Ov020_GetSlot(self->player, self->slot)->card)) {
        return 0;
    }
    Ov020_RefreshProhibitionExceptions(self->player, self->slot);
    return 0;
}
