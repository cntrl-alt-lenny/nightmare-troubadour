#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_player.h"

extern int Card_GetDefence(int id);

int Ov020_ResolveUnity(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int target;

    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            int i;
            int sum = 0;

            for (i = 0; i <= 4; i++) {
                if (Ov020_GetSlot(effect->player, i)->faceUp != 0) {
                    sum += Card_GetDefence(Ov020_GetSlot(effect->player, i)->card.id);
                }
            }
            Ov020_QueueAddSlotEffect(player, slot, effect->id, 2, sum);
        }
    }
    return 0;
}
