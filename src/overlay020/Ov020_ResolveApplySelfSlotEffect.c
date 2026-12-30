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
    u32 id : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveApplySelfSlotEffect(Ov020Effect *record, Ov020Effect *unusedPrevious) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->unk0_13 +
                            func_ov020_021ca8b8(effect->player, effect->slot)->unk0_22 * 2) {
        return 0;
    }
    if (func_ov020_021ca8b8(effect->player, effect->slot)->unkC != 0) {
        Ov020_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 3, 0);
    }
    return 0;
}
