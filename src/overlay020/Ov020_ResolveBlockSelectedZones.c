#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 targetCount : 3;
    u16 unk6_3 : 13;
    u16 targets[4];
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021d3e44(int player, int slot, int value);
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov020_ResolveBlockSelectedZones(Ov020Effect *record) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    int mask, i;

    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->unk0_13 +
                            func_ov020_021ca8b8(effect->player, effect->slot)->unk0_22 * 2) {
        return 0;
    }
    mask = 0;
    for (i = 0; i < effect->targetCount; i++) {
        u16 target = effect->targets[i];
        u8 zone = target >> 8;
        u8 side = target & 0xff;

        mask |= 1 << (zone + (side << 3));
    }
    func_ov020_021d3e44(effect->player, effect->slot, mask);
    Ov020_QueueAddPlayerEffect(effect->player, (u16)((u8)effect->player | ((u8)effect->slot << 8)), 6, 0);
    return 0;
}
