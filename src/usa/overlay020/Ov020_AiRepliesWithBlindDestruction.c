#include "../game/ov020_effect.h"

extern int Ov020_CountMonsters(int player);

int Ov020_AiRepliesWithBlindDestruction(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int opposingMonsters = Ov020_CountMonsters(1 - effect->player);

    return opposingMonsters > Ov020_CountMonsters(effect->player);
}
