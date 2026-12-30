#include "../game/ov020_field.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiUsesAmazonArcher(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int opponentLife = DUEL.players[(1 - effect->player) & 1].lifePoints;

    if (opponentLife <= 1200) {
        return 1;
    }
    return Ov020_CountMonsters(effect->player) > 2;
}
