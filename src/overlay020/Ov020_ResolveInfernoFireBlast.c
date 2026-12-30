#include "game/ov020_effect.h"

extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Card_GetAttack(int id);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);

int Ov020_ResolveInfernoFireBlast(Ov020Effect *effect) {
    Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
    if (effect->effectNegated) {
        return 0;
    }
    Ov020_DealEffectDamage(effect, 1 - effect->player, Card_GetAttack(0xff8));
    return 0;
}
