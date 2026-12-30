#include "../game/ov020_field.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiRepliesWithDestructionRing(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int ownLife = DUEL.players[effect->player & 1].lifePoints;
    int opponentLife;

    if (ownLife <= 1000) {
        return 0;
    }
    opponentLife = DUEL.players[(1 - effect->player) & 1].lifePoints;
    if (opponentLife <= 1000) {
        return 1;
    }
    return Ov020_CountMonsters(effect->player) > 2;
}
