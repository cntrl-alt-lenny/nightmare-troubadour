#include "../game/ov020_effect.h"

extern int func_ov020_021c7c78(int player);

int Ov020_CanActivateInfernoTempest(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->event == 0xf) {
        DamageEvent *damage = &effect->damage;

        if (damage->bits.target != effect->player) {
            return 0;
        }
        if (damage->bits.amount < 3000) {
            return 0;
        }
        return func_ov020_021c7c78(effect->player) != 0;
    }
    return 0;
}
