#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020EffectView;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_QueueChangeCappedCounters(int player, int slot, int change);

int Ov020_ResolveAddOneSelfCounter(Ov020Effect *record) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->unk0_13
                    + func_ov020_021ca8b8(effect->player, effect->slot)->unk0_22 * 2) {
        return 0;
    }
    Ov020_QueueChangeCappedCounters(effect->player, effect->slot, 1);
    return 0;
}
