#include "game/ov020_field.h"
#include "game/ov020_ai.h"

int Ov020_AiRepliesWithSangaKazejinSuijin(Ov020Effect *effect) {
    u16 *stats = effect->stats;
    int opponent = 1 - effect->player;
    int lifePoints = DUEL.players[opponent & 1].lifePoints;

    if ((int)stats[1] >= lifePoints) {
        return 1;
    }
    return stats[0] >= stats[1];
}
