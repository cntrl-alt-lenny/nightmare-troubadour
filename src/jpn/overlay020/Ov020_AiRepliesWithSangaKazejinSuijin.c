#include "../game/ov020_field.h"

int Ov020_AiRepliesWithSangaKazejinSuijin(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    u16 *stats = effect->stats;
    int opponent = 1 - effect->player;
    int lifePoints = DUEL.players[opponent & 1].lifePoints;

    if ((int)stats[1] >= lifePoints) {
        return 1;
    }
    return stats[0] >= stats[1];
}
