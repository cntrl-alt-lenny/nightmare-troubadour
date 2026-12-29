#include "game/ov020_battle.h"
#include "game/ov020_chain.h"
#include "game/ov020_slot_effects.h"

/* During damage calculation, if this slot attacks or is attacked and has no node of this card with value 0. */
int Ov020_CanActivateInjectionFairyLily(Ov020Effect *effect) {
    int player, slot;

    if (effect->event != EVENT_CALCULATE_DAMAGE) {
        return 0;
    }
    player = effect->player;
    slot = effect->slot;
    if (Ov020_SlotHasEffectValue(player, slot, effect->id, 0) != 0) {
        return 0;
    }
    if (BATTLE.player != effect->player || BATTLE.slot != effect->slot) {
        if (BATTLE.other != effect->player || BATTLE.otherSlot != effect->slot) {
            goto no;
        }
    }
    return 1;
no:
    return 0;
}
