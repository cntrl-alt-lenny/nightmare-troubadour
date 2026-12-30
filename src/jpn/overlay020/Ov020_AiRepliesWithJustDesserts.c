#include "../game/ov020_field.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiRepliesWithJustDesserts(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int opponent = 1 - effect->player;
    int monsters = func_ov020_021c1c68(opponent);
    int lifePoints = DUEL.players[opponent & 1].lifePoints;

    if (monsters * 500 >= lifePoints) {
        return 1;
    }
    return func_ov020_021c1c68(opponent) > 1;
}
