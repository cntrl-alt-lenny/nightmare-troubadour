#include "game/ov020_areas.h"
#include "../game/ov020_slot_stats.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_queue_moves.h"

int Ov020_ResolveEquipSelfFromGrave(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int packed;
    int targetPlayer, targetSlot, index;

    if (Ov020_FindInGrave(effect->player, effect->copy) < 0) {
        return 0;
    }
    if (Ov020_FindFreeSpellZone(effect->player) == -1) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &packed) != 0) {
        targetPlayer = (unsigned char)packed;
        targetSlot = (unsigned char)((u16)packed >> 8);
        if (Ov020_EffectStillFitsSlot(effect, targetPlayer, targetSlot) != 0) {
            index = Ov020_FindFreeSpellZone(effect->player);
            Ov020_QueueMoveCopyToSlot(effect->player, GRAVE, effect->copy, effect->player, index, 1,
                    0);
            Ov020_QueueEquipLink(effect->player, (u16)((unsigned char)effect->player |
                    ((unsigned char)index << 8)), (u16)((unsigned char)targetPlayer |
                            ((unsigned char)targetSlot <<
                    8)));
        }
    }
    return 0;
}
