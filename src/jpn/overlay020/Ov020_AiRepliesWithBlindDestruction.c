#include "../game/ov020_effect.h"

extern int func_ov020_021c1c68(int player);

int Ov020_AiRepliesWithBlindDestruction(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int opposingMonsters = func_ov020_021c1c68(1 - effect->player);

    return opposingMonsters > func_ov020_021c1c68(effect->player);
}
