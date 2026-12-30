#include "../game/ov020_effect.h"

void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value) {
    if (effect == 0) {
        return;
    }
    effect->targets[effect->choiceCount] = value;
    effect->choiceCount++;
}
