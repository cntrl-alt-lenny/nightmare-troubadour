#include "../game/ov020_effect.h"

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_CountFaceUpCardsOf(int player, int id);

int func_ov020_021f3f4c(Ov020Effect *effect, Ov020Effect *context) {
    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    return Ov020_CountFaceUpCardsOf(effect->player, 0x129e) != 0;
}
