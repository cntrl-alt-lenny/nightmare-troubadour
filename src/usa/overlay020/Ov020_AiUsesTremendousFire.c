#include "../game/ov020_field.h"

/* Yes if the opponent has fewer life points than the computer has plus 500. */
int Ov020_AiUsesTremendousFire(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = effect->player;
    int opponent = 1 - player;
    int ownLife, opponentLife;

    player &= 1;
    opponent &= 1;
    ownLife = DUEL.players[player].lifePoints;
    opponentLife = DUEL.players[opponent].lifePoints;
    return opponentLife < ownLife + 500;
}
