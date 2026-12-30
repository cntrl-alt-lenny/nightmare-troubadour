#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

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
    if (gOv020_Duel_DeckCount[effect->player & 1].value == 0) {
        if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
            return 0;
        }
    }
    return 1;
}
