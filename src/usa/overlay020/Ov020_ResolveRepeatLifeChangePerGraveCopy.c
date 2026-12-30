#include "../game/ov020_effect_steps.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_costs.h"
#include "../game/ov020_queue.h"

int Ov020_ResolveRepeatLifeChangePerGraveCopy(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;

    if (effect->effectNegated) {
        return 0;
    }
    switch (effect->id) {
    case NUMINOUS_HEALER:
        Ov020_QueueGainLifePoints(effect->player, 1000);
        for (i = 0; i < Ov020_CountInGraveByExactId(effect->player, effect->id); i++) {
            Ov020_QueueGainLifePoints(effect->player, 500);
        }
        break;
    case ATTACK_AND_RECEIVE:
        Ov020_DealEffectDamage(effect, 1 - effect->player, 700);
        for (i = 0; i < Ov020_CountInGraveByExactId(effect->player, effect->id); i++) {
            Ov020_DealEffectDamage(effect, 1 - effect->player, 300);
        }
        break;
    }
    return 0;
}
