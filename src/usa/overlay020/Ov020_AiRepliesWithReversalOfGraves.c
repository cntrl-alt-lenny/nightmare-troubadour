#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CountInHand(int player, int cardId);
extern int Ov020_CountSlotMatches(int player, int cardId);

int Ov020_AiRepliesWithReversalOfGraves(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = effect->player;
    int opponent = 1 - player;
    u32 count = gOv020_Duel_GraveCount[opponent & 1].value;

    if (count >= gOv020_Duel_DeckCount[opponent & 1].value) {
        return 0;
    }
    if (count >= gOv020_Duel_GraveCount[player & 1].value) {
        return 0;
    }
    if (count != 0) {
        if (Ov020_CountInHand(player, 0x12f9) != 0 ||
                Ov020_CountSlotMatches(effect->player, 0x12f9) != 0) {
            return 0;
        }
    }
    return 1;
}
