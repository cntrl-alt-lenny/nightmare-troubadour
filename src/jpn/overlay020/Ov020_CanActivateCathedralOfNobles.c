#include "../game/ov020_effect.h"

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountActiveCards(int id);

int Ov020_CanActivateCathedralOfNobles(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    return Ov020_CountActiveCards(0x1332) <= 0;
}
