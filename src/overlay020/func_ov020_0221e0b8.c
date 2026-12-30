#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 unk2;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 targetCount : 3;
    u16 unk6;
    u16 targets[6];
    u8 unk14;
} Ov020EffectView;

extern int func_ov020_021bdbe4(int copy);
extern u32 Card_GetLevel(int id);

int func_ov020_0221e0b8(Ov020Effect *record) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    switch (effect->id) {
    case 0x140b:
    case 0x15a3:
    case 0x1768:
        return effect->targets[0];
    case 0x169f:
        return Card_GetLevel(func_ov020_021bdbe4(effect->unk14));
    case 0x17f5:
        return effect->targets[1];
    case 0x179a:
    case 0x18c5:
        return effect->copy;
    case 0x187f:
        return func_ov020_021bdbe4(effect->unk14);
    }
    return 0;
}
