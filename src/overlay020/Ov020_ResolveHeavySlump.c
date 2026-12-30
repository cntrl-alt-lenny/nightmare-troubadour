#include "game/ov020_field.h"
#include "game/ov020_effect_choices.h"
#include "game/ov020_chain.h"
#include "game/ov020_effect_steps.h"
#include "game/ov020_piles.h"
#include "game/ov020_queue_moves.h"

#define SHUFFLE_BOTH EFFECTS.dieAttempt

/* Shuffle both Decks if the opponent returned a card belonging to the other player. */
int Ov020_ResolveHeavySlump(Ov020Effect *effect) {
    int opponent = 1 - effect->player;
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        SHUFFLE_BOTH = 0;
        /* fall through */
    case 0x7f: {
        if (DUEL.players[opponent & 1].handCount != 0) {
            if (opponent != DUEL.players[opponent & 1].hand[0].player) {
                SHUFFLE_BOTH = 1;
            }
            Ov020_QueueMoveCopyHandToDeck(opponent, 0, 1);
            return 0x7f;
        }
        return 0x7e;
    }
    case 0x7e:
        Ov020_QueueDeckShuffle(opponent);
        if (SHUFFLE_BOTH != 0) {
            Ov020_QueueDeckShuffle(1 - opponent);
        }
        return 0x7d;
    case 0x7d:
        Ov020_QueueEffectDraw(opponent, 2);
        return 0;
    default:
        return 0;
    }
}
