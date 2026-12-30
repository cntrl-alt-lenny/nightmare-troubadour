#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 5;
    u16 unk4_5 : 8;
    u16 unk4_13 : 3;
} Ov020EffectView;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern void func_ov020_021d3a50(int cardId);

int Ov020_ResolveReplaceFieldSpell(Ov020Effect *record, Ov020Effect *unusedPrevious) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    u32 opposingFieldId = func_ov020_021ca8b8(1 - effect->player, 10)->unk0;
    int side;
    int slot;

    if (effect->unk4_5 != func_ov020_021ca8b8(effect->player, effect->slot)->unk0_13 +
                              func_ov020_021ca8b8(effect->player, effect->slot)->unk0_22 * 2) {
        return 0;
    }
    if (opposingFieldId != 0 && func_ov020_021ca8b8(1 - effect->player, 10)->unkC != 0) {
        Ov020_DestroySlotBySourceId(1 - effect->player, 10, 1, 0);
    }
    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= 4; slot++) {
            if (func_ov020_021ca8b8(side, slot)->unk0 != 0 &&
                    func_ov020_021ca8b8(side, slot)->unkC != 0) {
                Ov020_QueueAddSlotEffect(side, slot, (u8)effect->player | ((u8)effect->slot << 8), 9, 0);
            }
        }
    }
    if (effect->id != opposingFieldId) {
        func_ov020_021d3a50(effect->id);
    }
    return 0;
}
