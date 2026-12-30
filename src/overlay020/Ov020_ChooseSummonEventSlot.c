#include "game/ov020_effect.h"

typedef struct {
    char pad0[4];
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
    u32 unk14_0 : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 unk14_13 : 19;
} Ov020EffectView;

int Ov020_ChooseSummonEventSlot(Ov020Effect *record) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    effect->choiceCount = effect->targetCount = 0;
    Ov020_AddTarget((Ov020Effect *)effect, effect->player, effect->slot);
    return 1;
}
