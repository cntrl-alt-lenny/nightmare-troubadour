#include "../game/ov020_turn_view.h"
#include "game/ov020_areas.h"
#include "../game/ov020_field.h"
#include "../game/ov020_turn.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_effects.h"
#include "../game/card_text.h"
#include "../game/ov020_events.h"
#include "../game/ov020_selection.h"
#include "../game/ov020_slot_effects.h"

enum { PLAYER_STARTED = 3, UNION_LINK = 11 };

extern int Card_IsUnion(int id);
extern int Card_IsUsableByEitherPlayer(int cardId);

/* Can the acting player start the effect of this face-up card? A monster in the back row must be a
 * Union in use as equipment. Pending events are tried one by one until one passes. The
 * last one tried stays in the effect. */
int Ov020_CanUseFaceUpEffect(Ov020Effect *effect, Ov020Effect *previous) {
    u32 i;
    int equipped;
    int actingPlayer = effect->player ^ effect->swapPlayer;

    if (actingPlayer == DUEL_INFO.localPlayer) {
        data_ov020_0227f9cc.actionBlockReason = 4;
    }
    if (effect->id == 0) {
        return 0;
    }
    effect->category = PLAYER_STARTED;
    if (Ov020_GetSlot(effect->player, effect->slot)->faceUp == 0) {
        return 0;
    }
    if (Ov020_HasPlayerStartedEffect(effect->id) == 0) {
        return 0;
    }
    if (effect->swapPlayer) {
        if (Card_IsUsableByEitherPlayer(effect->id) == 0) {
            return 0;
        }
    }
    if (Card_IsMonster(effect->id)) {
        if (effect->slot >= FIRST_BACK_ROW) {
            if (Card_IsUnion(effect->id) == 0) {
                return 0;
            }
            equipped = Ov020_GetEquippedSlot(effect->player, effect->slot);
            if (equipped == NO_LINK) {
                return 0;
            }
            if (Ov020_GetSlotLinkKind((u8)equipped, (u8)(equipped >> 8), effect->player,
                    effect->slot) != UNION_LINK) {
                return 0;
            }
        }
    } else {
        if (effect->slot < FIRST_BACK_ROW) {
            return 0;
        }
    }
    if (EFFECTS.eventCount == 0) {
        if (Ov020_IsActivationTimingAllowed(effect, previous) &&
                Ov020_CheckEffectActivation(effect, previous)) {
            return 1;
        }
    } else {
        for (i = 0; i < EFFECTS.eventCount; i++) {
            effect->event = EFFECTS.events[i];
            effect->value = EFFECTS.details[i];
            if (Ov020_IsActivationTimingAllowed(effect, previous) &&
                    Ov020_CheckEffectActivation(effect, previous)) {
                return 1;
            }
        }
    }
    return 0;
}
