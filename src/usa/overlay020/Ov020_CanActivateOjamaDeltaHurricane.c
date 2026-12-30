#include "../game/ov020_effect.h"

extern int Ov020_CountFaceUpCardsOf(int player, int id);

int Ov020_CanActivateOjamaDeltaHurricane(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CountFaceUpCardsOf(effect->player, 0x1681) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpCardsOf(effect->player, 0x16b3) == 0) {
        return 0;
    }
    return Ov020_CountFaceUpCardsOf(effect->player, 0x16b4) != 0;
}
