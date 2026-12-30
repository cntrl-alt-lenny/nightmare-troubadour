#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"

int Ov020_ResolveZeroAttackerAttack(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        int target = Ov020_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (Ov020_GetSlot(player, slot)->faceUp != 0) {
            Ov020_QueueAddSlotEffect(player, slot, 0x1119, 4, 0);
        }
    }
    return 0;
}
