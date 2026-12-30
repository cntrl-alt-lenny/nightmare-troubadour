#include "game/ov020_areas.h"
#include "../game/ov020_slot_stats.h"
#include "../game/ov020_activation.h"
#include "../game/ov020_activation_summon.h"

int Ov020_CanActivateUnionEquipOrSummon(Ov020Effect *effect, Ov020Effect *context) {
    if (Ov020_CanActivateOncePerTurn(effect, context) == 0) {
        return 0;
    }
    if (effect->slot <= LAST_MONSTER_SLOT) {
        return Ov020_FindFreeSpellZone(effect->player) >= 0;
    }
    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) != 0) {
        return 2;
    }
    return 0;
}
