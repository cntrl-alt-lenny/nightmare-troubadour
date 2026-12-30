#include "../game/ov020_effect.h"

extern int func_02029868(int id);

int Ov020_AiIsFirstTargetOrBroadThreat(Ov020Effect *effect, Ov020Effect *previous) {
    int target;
    u16 packed;
    u8 slot;
    int i;

    if (!previous) {
        return 0;
    }
    switch (previous->targetCount) {
    default:
        for (i = 0; i < previous->targetCount; i++) {
            target = Ov020_GetTargetSlot(previous, 0);
            packed = (u16)target;
            slot = (u8)(packed >> 8);
            if ((target & 0xff) == effect->player && slot == effect->slot) {
                return 1;
            }
            return 0;
        }
        break;
    case 0:
        if (func_02029868(previous->id)) {
            return 1;
        }
        break;
    }
    return 0;
}
