#include "../game/ov020_effect.h"

extern int Ov020_ReturnSlotToDeck(Ov020Effect *effect, int player, int slot);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveReturnSelfToDeckAndShuffle(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    Ov020_ReturnSlotToDeck(effect, effect->player, effect->slot);
    Ov020_QueueDeckShuffle(effect->player);
    return 0;
}
