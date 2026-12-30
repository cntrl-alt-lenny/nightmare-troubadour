#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_TryAddSlotEffect(Ov020Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);
extern int func_ov020_021c4b94(int player, int slot);

int Ov020_ResolveMagiciansUnite(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int targetPlayer, i, targetSlot;
    int target;

    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        target = Ov020_GetTargetSlot(effect, 0);
        targetPlayer = (u8)target;
        targetSlot = (u8)((u16)target >> 8);
        if (Ov020_EffectStillFitsSlot(effect, targetPlayer, targetSlot) != 0) {
            Ov020_TryAddSlotEffect(effect, targetPlayer, targetSlot, effect->id, 2, 1);
            for (i = 0; i <= 4; i++) {
                if (i != targetSlot && Ov020_GetSlot(effect->player, i)->card.id != 0
                        && Ov020_GetSlot(effect->player, i)->faceUp != 0
                        && Ov020_GetSlot(effect->player, i)->battlePosition == 0
                        && func_ov020_021c4b94(effect->player, i) == 0x12) {
                    Ov020_TryAddSlotEffect(effect, effect->player, i, effect->id, 2, 0);
                }
            }
        }
    }
    return 0;
}
