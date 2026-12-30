#include "game/ov020_effect.h"

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u8 pad4[0x14 - 0x4];
    u8 unk14;
} Ov020EffectView;

extern u32 Ov020_FindCard(u32 copy);
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);

int Ov020_StartCheckSourceAndQueueActivation(Ov020Effect *record) {
    Ov020EffectView *effect = (Ov020EffectView *)record;
    u32 location = Ov020_FindCard(effect->unk14);

    if (effect->player == (u8)location && effect->slot == (u8)((u16)location >> 8)) {
        if ((u16)(location >> 16) == 0xffff) {
            func_ov020_021da788(effect->player, effect->slot - 5, 4, 1);
        } else {
            func_ov020_021da788(effect->player, effect->slot, 4, 1);
        }
    }
    return 1;
}
