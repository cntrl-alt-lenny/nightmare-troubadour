#include "game/ov020_effect.h"

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern void Ov020_QueueSetPlayerFlag(int player, int bit, int enabled);
extern int Ov020_GetSlotAttack(int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6fc0(int player, int slot);
extern int Ov020_DestroySlots(Ov020Effect *effect, int mask);

int Ov020_ResolveMakiu(Ov020Effect *effect) {
    int target;
    int player, slot, attack, i, slotMask, bit, other;

    Ov020_QueueSetPlayerFlag(effect->player, 0x12, 1);
    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &target)) {
        player = (u8)target;
        slot = (u8)((u16)target >> 8);
        if (Ov020_EffectStillFitsSlot(effect, player, slot)) {
            attack = Ov020_GetSlotAttack(player, slot);
            other = 1 - player;
            slotMask = 0;
            bit = other * 16;
            for (i = 0; i < 5; i++, bit++) {
                if (func_ov020_021ca8b8(other, i)->id != 0 && func_ov020_021ca8b8(other, i)->unkC != 0) {
                    if (func_ov020_021c6fc0(other, i) <= attack) {
                        slotMask |= 1 << bit;
                    }
                }
            }
            Ov020_DestroySlots(effect, slotMask);
        }
    }
    return 0;
}
