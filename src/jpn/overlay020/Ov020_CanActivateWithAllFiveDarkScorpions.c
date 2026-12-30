#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CountFaceUpCardsOf(int player, int id);

int Ov020_CanActivateWithAllFiveDarkScorpions(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (data_ov020_0227f9cc.turnPlayer != effect->player) {
        return 0;
    }
    if (data_ov020_0227f9cc.phase > 3) {
        return 0;
    }
    if (Ov020_CountFaceUpCardsOf(effect->player, 0x1532) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpCardsOf(effect->player, 0x161e) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpCardsOf(effect->player, 0x1656) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpCardsOf(effect->player, 0x1685) == 0) {
        return 0;
    }
    return Ov020_CountFaceUpCardsOf(effect->player, 0x1686) != 0 ? 2 : 0;
}
