#include "game/ov020_chain.h"

extern int Ov020_CheckPackedEffectActivation(unsigned int packed, u16 copy, int value);

int Ov020_CanActivateAreaEffectById(int player, u32 cardId) {
    u32 packed = (((u32)player << 31) & 0x80000000u) | (0x400000u | (NO_EFFECT_SLOT << 16)) |
                 (cardId & 0xffffu);
    return Ov020_CheckPackedEffectActivation(packed, 0, 0);
}
