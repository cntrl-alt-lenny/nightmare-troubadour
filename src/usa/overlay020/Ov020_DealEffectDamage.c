#include "../game/ov020_effect.h"

extern void Ov020_QueueLoseLifePointsByEffect(int player, int amount, int byOpponent, u16 cardId);

void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount) {
    Ov020_QueueLoseLifePointsByEffect(side, amount, side != (effect->player ^ effect->swapPlayer),
            effect->id);
}
