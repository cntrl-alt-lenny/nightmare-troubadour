#include "../game/ov020_effect.h"
#include "../game/ov020_events.h"

int Ov020_CheckPackedEffectActivation(u32 packed, u16 copy, int value) {
    Ov020Effect effect = {0};
    effect.id = packed;
    effect.player = (packed & 0x80000000) >> 31;
    effect.swapPlayer = (u16)((packed & 0x1000000) >> 24);
    effect.category = (u16)((packed & 0xe00000) >> 21);
    effect.slot = (u16)((packed & 0x1f0000) >> 16);
    effect.event = (u16)((packed & 0x7e000000) >> 25);
    effect.copy = copy;
    effect.value = value;
    return Ov020_CheckEffectActivation(&effect, 0);
}
