/* Ov020_FitsSameSideAlternateMonster: guard c<5, guard b==(Ov020_GetTargetSlot(effect,0)&0xff),
 * then forward (effect,b,c) to Ov020_IsAlternateEffectTarget. */
#include "../game/ov020_effect.h"
#include "../game/ov020_choose_targets.h"

struct Ov020Effect;

int Ov020_FitsSameSideAlternateMonster(Ov020Effect *effect, int b, int c) {
    if (c >= 5) return 0;
    if (b != (Ov020_GetTargetSlot(effect, 0) & 0xff)) return 0;
    return Ov020_IsAlternateEffectTarget(effect, b, c);
}
