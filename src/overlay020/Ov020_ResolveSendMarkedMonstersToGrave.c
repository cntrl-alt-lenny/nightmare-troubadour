#include "game/ov020_shared.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 unk4_0 : 2;
    u16 effectNegated : 1;
    u16 unk4_3 : 2;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020EffectView;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Unk_021ca8b8;

extern Ov020DuelView data_ov020_0228204c;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_SendSlotToGrave(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveSendMarkedMonstersToGrave(Ov020EffectView *effect) {
    int i;
    int side;
    int slot;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->index * 2
            + func_ov020_021ca8b8(effect->player, effect->slot)->player) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        side = data_ov020_0228204c.turnPlayer ^ i;
        for (slot = 0; slot < 5; slot++) {
            if (Ov020_SlotHasEffect(side, slot, 0x12ea) != 0) {
                Ov020_SendSlotToGrave((Ov020Effect *)effect, side, slot);
            }
        }
    }
    return 0;
}
