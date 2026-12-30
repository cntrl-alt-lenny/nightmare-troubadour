#include "game/ov020_effect.h"
#include "game/ov020_player.h"

int Ov020_CanActivateInDefencePosition(Ov020Effect *self) {
    return Ov020_GetSlot(self->player, self->slot)->battlePosition != 0;
}
