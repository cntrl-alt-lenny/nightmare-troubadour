#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"
#include "game/ov020_effect_choices.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_leave_field.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_queue_moves.h"

/* Two chain fields that other effects use for other things keep these between the steps. */
#define DRAW_COUNT EFFECTS.targetIndex
#define SHUFFLE_OTHER_DECK EFFECTS.dieAttempt

/* Returns the target to the Deck (a Fusion Monster to the Extra Deck) and then the hand, one card
 * per step. After the shuffle the player draws as many cards as were in the hand. The other Deck
 * is shuffled too if a card in the hand belonged to the other player. */
int Ov020_ResolveMonsterRecovery(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int target;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov020_IsTargetStillThere(effect, 0, 0)) {
            target = Ov020_GetTargetSlot(effect, 0);
            if (!Ov020_ReturnSlotToDeck(effect, (u8)target, (u8)((u16)target >> 8))) {
                return 0;
            }
            DRAW_COUNT = gOv020_HandCounts[effect->player & 1].value;
            SHUFFLE_OTHER_DECK = 0;
            return 0x7f;
        }
        return 0;
    case 0x7f:
        if (gOv020_HandCounts[effect->player & 1].value) {
            if (effect->player != DUEL.players[effect->player & 1].hand[0].player) {
                SHUFFLE_OTHER_DECK = 1;
            }
            Ov020_QueueMoveCopyHandToDeck(effect->player, 0, 1);
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        Ov020_QueueDeckShuffle(effect->player);
        if (SHUFFLE_OTHER_DECK) {
            Ov020_QueueDeckShuffle(1 - effect->player);
        }
        return 0x7d;
    case 0x7d:
        Ov020_QueueEffectDraw(effect->player, DRAW_COUNT);
        return 0x7c;
    default:
        return 0;
    }
}
