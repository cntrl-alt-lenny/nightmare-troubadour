#include "../game/ov020_effect.h"
#include "../game/ov020_queue_moves.h"

int Ov020_ResolveShuffleOwnDeck(Ov020Effect *p, Ov020Effect *unusedPrevious) {
    Ov020_QueueDeckShuffle(p->player);
    return 0;
}
