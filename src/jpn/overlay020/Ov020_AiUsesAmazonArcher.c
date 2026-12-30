#include "../game/ov020_field.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiUsesAmazonArcher(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int opponentLife = DUEL.players[(1 - effect->player) & 1].lifePoints;

    if (opponentLife <= 1200) {
        return 1;
    }
    return func_ov020_021c1c68(effect->player) > 2;
}
