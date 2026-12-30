#include "../game/ov020_effect_steps.h"
#include "../game/ov020_choose_targets.h"
#include "../game/ov020_leave_field.h"

int Ov020_TryDestroyFirstTarget(Ov020Effect *effect) {
    int target;
    u16 location;
    int player, slot;

    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        location = (u16)target;
        player = target & 0xff;
        slot = (location >> 8) & 0xff;
        if (Ov020_EffectStillFitsSlot(effect, player, slot) != 0) {
            if (Ov020_TryDestroySlot(effect, player, slot) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
