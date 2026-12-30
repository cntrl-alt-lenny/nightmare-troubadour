#include "../game/ov020_effect.h"

extern void Ov020_QueueMoveCopyGraveToDeck(int player, int copy, int flag);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_0220ff98(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_QueueMoveCopyGraveToDeck(effect->player, effect->copy, 1);
    Ov020_QueueDeckShuffle(effect->player);
    return 0;
}
