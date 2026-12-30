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
    u32 copyLow : 1;
    u32 unk0_14 : 8;
    u32 copyHigh : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveLinkTargetToActiveMonster(Ov020Effect *record) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    int location;

    if (effect->copy != func_ov020_021ca8b8(effect->player, effect->slot)->copyLow
            + func_ov020_021ca8b8(effect->player, effect->slot)->copyHigh * 2) {
        return 0;
    }
    if (Ov020_IsTargetStillThere((Ov020Effect *)effect, 0, &location) != 0) {
        int player = location & 0xff;
        int slot = ((u16)location >> 8) & 0xff;

        if (Ov020_EffectStillFitsSlot((Ov020Effect *)effect, player, slot) != 0) {
            Ov020_QueueAddSlotEffect(player, slot,
                    (u16)((u8)effect->player | ((u8)effect->slot << 8)), 0x106, 0);
        }
    }
    return 0;
}
