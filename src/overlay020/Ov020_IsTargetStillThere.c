#include "game/ov020_effect.h"

typedef struct {
    u32 unk0_0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
} Unk_Card;

typedef struct {
    Unk_Card unk0;
    int unk4;
    int unk8;
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 unk0_0 : 2;
    u16 unk0_2 : 14;
} Unk_02281ff4;

typedef struct {
    u16 player : 1;
    u16 slot : 4;
    u16 copy : 8;
    u16 state : 2;
    u16 unk0_15 : 1;
} Ov020PackedTargetView;

typedef struct {
    u8 pad0[4];
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    Ov020PackedTargetView targets[6];
} Ov020EffectView;

extern Unk_02281ff4 data_ov020_02281ff4[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int Ov020_IsTargetStillThere(Ov020Effect *record, int index, int *location) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    Ov020PackedTargetView *target = &effect->targets[index];
    u32 copy;

    if (location != 0) {
        *location = (u16)((u8)target->player | ((u8)target->slot << 8));
    }
    if (index >= effect->choiceCount) {
        return 0;
    }
    if (func_ov020_021ca8b8(target->player, target->slot)->unk0.unk0_0 == 0) {
        return 0;
    }
    copy = target->copy;
    if (copy != func_ov020_021ca8b8(target->player, target->slot)->unk0.unk0_13 +
                    func_ov020_021ca8b8(target->player, target->slot)->unk0.unk0_22 * 2) {
        return 0;
    }
    return target->state == data_ov020_02281ff4[copy].unk0_0;
}
