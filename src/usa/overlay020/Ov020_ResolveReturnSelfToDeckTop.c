#include "../game/ov020_queue_moves.h"

int Ov020_ResolveReturnSelfToDeckTop(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_QueueMoveCopyGraveToDeck(effect->player, effect->copy, 1);
    return 0;
}
