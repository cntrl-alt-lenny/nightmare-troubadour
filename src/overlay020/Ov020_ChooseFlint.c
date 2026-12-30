#include "game/ov020_slot_stats.h"
#include "game/ov020_effect.h"
#include "game/ov020_choose_targets.h"

/* Ov020_ChooseFlint: guard chain -- bail -1 if Ov020_FindFreeSpellZone(self->player)
 * is -1, bail -1 if Ov020_CountFittingSlots(self) is 0, else tail-call
 * Ov020_ChooseFieldTarget(self, b). */

int Ov020_ChooseFlint(Ov020Effect *self, Ov020Effect *b) {
    if (Ov020_FindFreeSpellZone(self->player) == -1) return -1;
    if (Ov020_CountFittingSlots(self) == 0) return -1;
    return Ov020_ChooseFieldTarget(self, b);
}
