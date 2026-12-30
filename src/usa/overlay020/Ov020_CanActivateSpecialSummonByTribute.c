#include "../game/ov020_effect.h"

extern int Ov020_CountActiveCards(int id);
extern int Ov020_CanSpecialSummon(int player);

int Ov020_CanActivateSpecialSummonByTribute(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CountActiveCards(0x13f2) > 0) {
        return 0;
    }
    return Ov020_CanSpecialSummon(effect->player) != 0;
}
