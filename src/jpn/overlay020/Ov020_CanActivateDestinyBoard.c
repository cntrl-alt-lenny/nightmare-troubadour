#include "../game/ov020_effect.h"
#include "../game/ov020_slot_stats.h"

int Ov020_CanActivateDestinyBoard(Ov020Effect *self, Ov020Effect *unusedContext) {
    return Ov020_FindFreeSpellZone(self->player) >= 0;
}
