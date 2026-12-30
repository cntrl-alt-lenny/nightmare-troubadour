#include "game/ov020_field.h"
#include "game/ov020_chain.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_battle.h"
#include "game/ov020_effects.h"
#include "game/ov020_resolve.h"

int Ov020_ResolveLinkSelfToBattleSlot(Ov020Effect *effect, Ov020Effect *previous) {
    if ((DUEL.flags & 1)) {
        return 0;
    }
    if (!((DUEL.flags >> 1) & 1)) {
        return 0;
    }
    if (Ov020_RunCanActivateTest(effect, previous) != 2) {
        return 0;
    }
    if (Ov020_GetSlot(BATTLE.player, BATTLE.slot)->card.id) {
        Ov020_TryAddSlotEffect(effect, BATTLE.player, BATTLE.slot,
                (u16)((u8)effect->player | ((u8)effect->slot << 8)), 8, 0);
    }
    return 0;
}
