#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020PlayerCount data_ov020_0228105c[];

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_CountFaceUpCards(int cardId);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateElegantEgotist(Ov020Effect *effect, Ov020Effect *context) {
    int count = 0;

    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    count += Ov020_CountFaceUpCards(0xfe4);
    if (count == 0) {
        return 0;
    }
    if (data_ov020_0228105c[effect->player & 1].count == 0) {
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
    }
    return 1;
}
