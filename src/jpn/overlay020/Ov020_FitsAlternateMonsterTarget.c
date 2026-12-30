#include "../game/ov020_effect.h"
#include "../game/ov020_choose_targets.h"

int Ov020_FitsAlternateMonsterTarget(Ov020Effect *effect, int b, int c) {
    if (c >= 5) return 0;
    return Ov020_IsAlternateEffectTarget(effect, b, c);
}
