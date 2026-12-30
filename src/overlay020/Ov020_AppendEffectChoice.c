#include "game/ov020_effect.h"

typedef struct {
    char pad0[4];
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020EffectView;

void Ov020_AppendEffectChoice(Ov020Effect *record, u16 value) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    if (effect == 0) {
        return;
    }
    effect->targets[effect->choiceCount] = value;
    effect->choiceCount++;
}
