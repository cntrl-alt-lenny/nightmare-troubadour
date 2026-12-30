#include "../game/ov020_field.h"
#include "../game/ov020_field_counts.h"

int Ov020_AiRepliesWithJustDesserts(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int opponent = 1 - effect->player;
    int monsters = Ov020_CountMonsters(opponent);
    int lifePoints = DUEL.players[opponent & 1].lifePoints;

    if (monsters * 500 >= lifePoints) {
        return 1;
    }
    return Ov020_CountMonsters(opponent) > 1;
}
