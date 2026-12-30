#include "../game/ov020_effect.h"

extern int func_ov020_021c250c(int player, int cardId);
extern int Ov020_CountInHand(int player, int cardId);
extern int Ov020_CountInDeck(int player, int cardId);

int Ov020_AiShouldUseBurnCard(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int copiesInHand;

    if (func_ov020_021c250c(effect->player, 0x159b) != 0) {
        return 1;
    }
    copiesInHand = Ov020_CountInHand(effect->player, 0x159b);
    return copiesInHand + Ov020_CountInDeck(effect->player, 0x159b) == 0;
}
