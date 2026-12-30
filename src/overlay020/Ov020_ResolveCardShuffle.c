#include "game/ov020_field.h"
#include "game/ov020_chain.h"
#include "game/ov020_queue_moves.h"

/* targets[2] is the chosen option: 1 shuffles the player's own deck, 2 the opponent's. */
int Ov020_ResolveCardShuffle(Ov020Effect *effect) {
    switch (effect->targets[2]) {
    case 1: {
        u32 player = effect->player;

        if (DUEL.players[player & 1].deckCount != 0)
            Ov020_QueueDeckShuffle(player);
        break;
    }
    case 2: {
        u32 player = 1 - effect->player;

        if (DUEL.players[player & 1].deckCount != 0)
            Ov020_QueueDeckShuffle(player);
        break;
    }
    }
    return 0;
}
