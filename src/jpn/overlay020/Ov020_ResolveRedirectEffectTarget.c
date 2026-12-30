#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int Ov020_ResolveRedirectEffectTarget(Ov020Effect *effect, Ov020Effect *previous) {
    int target;

    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        if (Ov020_GetSlot((u8)target, (u8)((u16)target >> 8))->card.id != 0) {
            previous->targets[0] = effect->targets[0];
        }
    }
    return 0;
}
