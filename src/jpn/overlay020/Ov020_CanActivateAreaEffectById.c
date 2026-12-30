#include "../game/ov020_events.h"
#include "../game/ov020_chain.h"

int Ov020_CanActivateAreaEffectById(int player, int cardId) {
    u32 packed = (((u32)player << 31) & 0x80000000u) | (0x400000u | (NO_EFFECT_SLOT << 16)) |
                 (cardId & 0xffffu);
    return Ov020_CheckPackedEffectActivation(packed, 0, 0);
}
