#include "../game/ov020_queue_moves.h"

struct Ov020Effect;
int Ov020_ResolveReversalOfGraves(Ov020Effect *unusedEffect, Ov020Effect *unusedPrevious) {
    Ov020_QueueSwapDecksAndGraves();
    return 0;
}
