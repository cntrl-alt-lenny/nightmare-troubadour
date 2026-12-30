#include "game/ov020_chain_state.h"
#include "game/ov020_duel.h"

extern int Ov020_CountInDeck(int player, int cardId);
extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_FindInDeckByName(int player, int cardId);
extern void Ov020_StartSpecialSummonAskPosition(int player, Ov020CardWord *card, int arg2, u32 arg3);
extern void Ov020_QueueDeckShuffle(int player);

int func_ov020_02205574(Ov020Effect *effect) {
    int player = effect->player ^ effect->swapPlayer;
    int cardId = effect->id;
    int index;

    if (cardId == 0x1232) {
        cardId = 0x1117;
    }
    if (effect->effectNegated != 0) {
        return 0;
    }
    switch (gOv020_Chain.resolveResult) {
    case 0x80:
        if (Ov020_CountInDeck(player, (u16)cardId) == 0) {
            return 0;
        }
        if (Ov020_CanSpecialSummon(player) == 0) {
            return 0;
        }
        if (Ov020_CountFreeMonsterZones(player) != 0) {
            return 0x7f;
        }
        return 0;
    case 0x7f:
        index = Ov020_FindInDeckByName(effect->player, cardId);
        Ov020_StartSpecialSummonAskPosition(player, &gOv020_Duel.players[effect->player & 1].deck[index], 1, 1);
        return 0x7e;
    case 0x7e:
        Ov020_QueueDeckShuffle(effect->player);
        return 0;
    }
    return 0;
}
