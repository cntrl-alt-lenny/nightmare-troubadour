#include "../game/ov020_effect.h"

extern int Ov020_AiCompareBoards(int player);
extern int Ov020_CountMonsters(int player);
extern int Ov020_CountMonstersWithFilters(int side, int faceUpOnly, int attackOnly);

int func_ov020_02252de8(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_AiCompareBoards(effect->player) <= 0) {
        return 0;
    }
    if (Ov020_CountMonsters(1 - effect->player) == 0) {
        return 0;
    }
    return Ov020_CountMonstersWithFilters(1 - effect->player, 0, 1) == 0;
}
