#include "../game/ov020_field.h"
#include "../game/ov020_prediction.h"

int Ov020_AiRepliesWithRingOfDestruction(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int attack, defence;
    int player = effect->player;

    Ov020_AiGetHighestAttackAndDefense(1 - player, &attack, &defence, 1);
    if (attack > -1) {
        int side = effect->player;
        int ownLife = DUEL.players[side & 1].lifePoints;
        if (attack < ownLife) {
            int opponentLife = DUEL.players[(1 - side) & 1].lifePoints;
            if (attack >= opponentLife) {
                return 1;
            }
            if (attack >= 1500) {
                int remainingLife = opponentLife - attack;
                if (remainingLife < ownLife) {
                    return 1;
                }
            }
        }
    }
    {
        int owner = effect->player;
        Ov020_AiGetHighestAttackAndDefense(owner, &attack, &defence, 1);
        if (attack > -1) {
            int side = effect->player;
            int ownLife = DUEL.players[side & 1].lifePoints;
            if (attack < ownLife) {
                int opponentLife = DUEL.players[(1 - side) & 1].lifePoints;
                if (attack >= opponentLife) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
