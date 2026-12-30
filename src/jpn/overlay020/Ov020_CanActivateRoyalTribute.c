#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern int Ov020_CountMonstersInHand(int player);

int Ov020_CanActivateRoyalTribute(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CountFaceUpCardsOf(effect->player, 0x159d) == 0) {
        return 0;
    }
    if (gOv020_HandCounts[(1 - effect->player) & 1].value != 0) {
        return 1;
    }
    return Ov020_CountMonstersInHand(effect->player) != 0;
}
