#include "../game/ov020_effect.h"

int Ov020_CanActivateNutrientZ(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous != 0 && previous->id != effect->id) {
        return 0;
    }
    if (effect->event == 0xe) {
        DamageEvent *damage = &effect->damage;

        if (damage->bits.source != 1 - effect->player) {
            return 0;
        }
        if (damage->bits.target != effect->player) {
            return 0;
        }
        return damage->bits.amount >= 2000;
    }
    return 0;
}
