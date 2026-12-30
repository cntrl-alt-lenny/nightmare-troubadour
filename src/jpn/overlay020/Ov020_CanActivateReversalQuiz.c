#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CountHandExceptSource(Ov020Effect *effect, int player);
extern int Ov020_CountFieldCardsIncludingBattle(int player);
extern int Ov020_CountActiveCards(int id);

int Ov020_CanActivateReversalQuiz(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (gOv020_Duel_DeckCount[effect->player & 1].value == 0) {
        return 0;
    }
    if (Ov020_CountHandExceptSource(effect, effect->player) != 0 ||
            Ov020_CountFieldCardsIncludingBattle(effect->player) != 0) {
        if (Ov020_CountActiveCards(0x1332) > 0) {
            return 0;
        }
    }
    return 1;
}
