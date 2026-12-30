#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location) {
    Ov020PackedTarget *target = &effect->packedTargets[index];
    u32 copy;

    if (location != 0) {
        *location = (u16)((u8)target->player | ((u8)target->slot << 8));
    }
    if (index >= effect->choiceCount) {
        return 0;
    }
    if (Ov020_GetSlot(target->player, target->slot)->card.id == 0) {
        return 0;
    }
    copy = target->copy;
    if (copy != Ov020_GetSlot(target->player, target->slot)->card.player +
                    Ov020_GetSlot(target->player, target->slot)->card.index * 2) {
        return 0;
    }
    return target->state == data_ov020_0227f974[copy].count;
}
