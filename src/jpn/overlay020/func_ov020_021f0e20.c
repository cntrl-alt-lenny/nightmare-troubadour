#include "../game/ov020_effect.h"

extern int Ov020_FindFaceUpSpellOrTrap(int player, int cardId);

int func_ov020_021f0e20(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_FindFaceUpSpellOrTrap(1 - effect->player, 0x1102) >= 0;
}
