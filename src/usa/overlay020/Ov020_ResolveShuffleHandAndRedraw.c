#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"
#include "game/ov020_effect_choices.h"
#include "../game/ov020_chain.h"
#include "game/ov020_effect_cards.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_queue_moves.h"

int Ov020_ResolveShuffleHandAndRedraw(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int side;

    switch (effect->id) {
    case DISTURBANCE_STRATEGY:
    case MIND_WIPE:
        side = 1 - effect->player;
        break;
    case RELOAD:
        side = effect->player;
        break;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        EFFECTS.targetIndex = 0;
        /* The die counter flags whether the other deck also needs shuffling. */
        EFFECTS.dieAttempt = 0;
    case 0x7f:
        if (gOv020_HandCounts[side & 1].value) {
            if (side != DUEL.players[side & 1].hand[0].player) {
                EFFECTS.dieAttempt = 1;
                if (effect->id != MIND_WIPE) {
                    EFFECTS.targetIndex++;
                }
            } else {
                EFFECTS.targetIndex++;
            }
            Ov020_QueueMoveCopyHandToDeck(side, 0, 1);
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        Ov020_QueueDeckShuffle(side);
        if (EFFECTS.dieAttempt) {
            Ov020_QueueDeckShuffle(1 - side);
        }
        return 0x7d;
    case 0x7d:
        Ov020_QueueEffectDraw(side, EFFECTS.targetIndex);
        return 0x7c;
    }
    return 0;
}
