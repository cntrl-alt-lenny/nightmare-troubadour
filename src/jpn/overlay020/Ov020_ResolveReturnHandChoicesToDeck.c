#include "../game/ov020_turn_view.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_prompt.h"
#include "../game/ov020_field.h"
#include "game/ov020_effect_choices.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_turn.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_field_selection.h"
#include "../game/ov020_queue_moves.h"
#include "../game/ov020_selection.h"

/* Offers to return a hand card to the Deck, again and again until the player says no or the hand is
 * empty. The computer returns none. */
int Ov020_ResolveReturnHandChoicesToDeck(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (gOv020_HandCounts[effect->player & 1].value == 0) {
            return 0;
        }
        Ov020_AskYesNo(0x1e);
        return 0x7f;
    case 0x7f:
        if (data_ov020_0227f9cc.dialogResult == 0) {
            return 0;
        }
        func_ov020_0222a1bc(Ov020_GetOwnHandAction);
        return 0x7e;
    case 0x7e:
        if (Ov020_IsTargetPicked() != 0) {
            Ov020_QueueMoveCopyHandToDeck(effect->player, data_ov020_0227f9cc.selectedIndex, 0);
        }
        return RESOLVE_BEGIN;
    }
    return 0;
}
