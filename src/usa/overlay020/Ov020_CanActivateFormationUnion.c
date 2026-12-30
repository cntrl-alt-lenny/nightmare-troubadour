#include "../game/ov020_slot_stats.h"
#include "../game/ov020_activation_summon.h"

int Ov020_CanActivateFormationUnion(Ov020Effect *effect, Ov020Effect *previous) {
    effect->targets[2] = 1;
    if (Ov020_FindFreeSpellZone(effect->player) >= 0) {
        if (Ov020_CountFittingSlots(effect) != 0) {
            return 2;
        }
    }
    effect->targets[2] = 2;
    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, previous) != 0) {
        if (Ov020_CountFittingSlots(effect) != 0) {
            return 2;
        }
    }
    return 0;
}
