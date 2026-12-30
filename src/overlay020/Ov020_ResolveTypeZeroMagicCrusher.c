#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 pad2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 2;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u16 discardChoice;
} Ov020EffectView;

typedef struct {
    u32 unk0 : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_DealEffectDamage(Ov020Effect *effect, int side, int amount);

int Ov020_ResolveTypeZeroMagicCrusher(Ov020Effect *record) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->index * 2
            + func_ov020_021ca8b8(effect->player, effect->slot)->player) {
        return 0;
    }
    if (effect->discardChoice != 0) {
        Ov020_DealEffectDamage((Ov020Effect *)effect, 1 - effect->player, 500);
    }
    return 0;
}
