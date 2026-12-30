#include "game/ov020_effect.h"

extern void func_ov020_021dd8cc(int player, int amount, int byOpponent, u16 cardId);

void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount) {
    func_ov020_021dd8cc(side, amount, side != (effect->player ^ effect->swapPlayer),
            effect->id);
}
