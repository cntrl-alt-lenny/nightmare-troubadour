#include "game/ov020_effect.h"

typedef struct {
    u8 pad0[0x14];
    u8 unk14;
} Ov020EffectView;

extern int func_ov020_021bdbe4(int idx);
extern int Card_GetAttack(int id);

int Ov020_AiHasEventCardAttackAtLeast1200(Ov020Effect *record) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    return Card_GetAttack(func_ov020_021bdbe4(effect->unk14)) >= 1200;
}
