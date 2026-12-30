#include "game/ov020_areas.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_choose_targets.h"

int Ov020_TargetsOneMonsterSlot(Ov020Effect *effect) {
    u16 target;
    u8 slot;

    if (effect->targetCount == 1) {
        /* The original cuts the returned u16 to 16 bits again; going through a u32 keeps that. */
        u32 value = Ov020_GetTargetSlot(effect, 0);
        target = (u16)value;
        slot = (u8)(target >> 8);
        if (slot <= LAST_MONSTER_SLOT) {
            return 1;
        }
    }
    return 0;
}
