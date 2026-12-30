#include "../game/ov020_effect.h"

u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index) {
    Ov020PackedTarget *place = &effect->packedTargets[index];

    return (u8)place->player | ((u8)place->slot << 8);
}
