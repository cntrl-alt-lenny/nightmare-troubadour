#include "../game/ov020_summon.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CanSpecialSummon(int player);

int Ov020_ResolveSummonSelfFromHand(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int handIndex = Ov020_FindInHand(effect->player, effect->copy);

    if (handIndex < 0) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(effect->player) == 0) {
        return 0;
    }
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    Ov020_StartSpecialSummonAskPosition(effect->player, &gOv020_Duel.players[effect->player & 1].hand[handIndex], 1, 0);
    return 0;
}
