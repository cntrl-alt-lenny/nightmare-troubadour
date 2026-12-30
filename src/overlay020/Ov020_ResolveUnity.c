#include "game/ov020_effect.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Card_GetDefence(int id);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveUnity(Ov020Effect *effect) {
    int target;

    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            int i;
            int sum = 0;

            for (i = 0; i <= 4; i++) {
                if (func_ov020_021ca8b8(effect->player, i)->unkC != 0) {
                    sum += Card_GetDefence(func_ov020_021ca8b8(effect->player, i)->unk0);
                }
            }
            Ov020_QueueAddSlotEffect(player, slot, effect->id, 2, sum);
        }
    }
    return 0;
}
