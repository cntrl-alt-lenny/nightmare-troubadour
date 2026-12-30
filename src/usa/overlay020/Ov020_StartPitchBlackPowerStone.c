#include "../game/ov020_effect.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_start_effect.h"

int Ov020_StartPitchBlackPowerStone(Ov020Effect *self, Ov020Effect *previous) {
    if (Ov020_StartOfferEffectAndApplyCost(self, previous) != 0) {
        if (self->category == 0) {
            Ov020_QueueChangeCappedCounters(self->player, self->slot, 3);
        }
        return 1;
    }
    return 0;
}
