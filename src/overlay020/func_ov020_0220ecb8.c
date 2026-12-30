#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int func_ov020_0220ecb8(Ov020Effect *effect) {
    int target;

    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov020_QueueAddSlotEffect(player, slot, effect->id,
                    (u16)(((u8)(data_ov020_0228204c.turnPlayer != effect->player) << 4) | 1),
                    effect->player);
        }
    }
    return 0;
}
