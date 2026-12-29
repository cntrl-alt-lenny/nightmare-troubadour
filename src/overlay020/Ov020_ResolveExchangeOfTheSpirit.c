#include "game/ov020_queue_moves.h"

struct Ov020Effect;
int Ov020_ResolveExchangeOfTheSpirit(struct Ov020Effect *x) {
    Ov020_QueueSwapDecksAndGraves();
    return 0;
}
