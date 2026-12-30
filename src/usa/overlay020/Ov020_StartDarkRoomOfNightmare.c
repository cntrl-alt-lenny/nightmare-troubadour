#include "../game/ov020_queue.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_duel.h"

int Ov020_StartDarkRoomOfNightmare(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    self->targets[0] = (int)Ov020_GetSlot(self->player, self->slot)->counter;
    Ov020_QueueSetSlotFlag(self->player, self->slot, 4, 0);
    Ov020_QueueSetSlotCounter(self->player, self->slot, 0);
    return 1;
}
