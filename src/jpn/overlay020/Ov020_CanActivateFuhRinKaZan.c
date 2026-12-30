#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CountFaceUpMonstersOfAttribute(int player, int attribute);
extern int Ov020_CountFieldCardsIncludingBattle(int player);

int Ov020_CanActivateFuhRinKaZan(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CountFaceUpMonstersOfAttribute(effect->player, 3) == 0 &&
        Ov020_CountFaceUpMonstersOfAttribute(1 - effect->player, 3) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpMonstersOfAttribute(effect->player, 4) == 0 &&
        Ov020_CountFaceUpMonstersOfAttribute(1 - effect->player, 4) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpMonstersOfAttribute(effect->player, 5) == 0 &&
        Ov020_CountFaceUpMonstersOfAttribute(1 - effect->player, 5) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpMonstersOfAttribute(effect->player, 6) == 0 &&
        Ov020_CountFaceUpMonstersOfAttribute(1 - effect->player, 6) == 0) {
        return 0;
    }
    if (Ov020_CountFieldCardsIncludingBattle(1 - effect->player) == 0 &&
        gOv020_HandCounts[(1 - effect->player) & 1].value == 0 &&
        gOv020_Duel_DeckCount[effect->player & 1].value < 2) {
        return 0;
    }
    return 1;
}
