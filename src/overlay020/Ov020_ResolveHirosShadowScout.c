#include "game/ov020_effect.h"

extern int func_ov020_021dc4f0(int player, int count, int reason);

int Ov020_ResolveHirosShadowScout(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    func_ov020_021dc4f0(1 - effect->player, 3, effect->id);
    return 0;
}
