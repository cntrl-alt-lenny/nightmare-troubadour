#include "../game/ov020_effect.h"

extern int func_ov020_0224b86c(int player);
extern int Ov020_AiCompareBoards(int player);

int Ov020_AiShouldClearOpposingMonsters(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (func_ov020_0224b86c(effect->player) != 0) {
        return 1;
    }
    if (Ov020_AiCompareBoards(effect->player) < 0) {
        return 1;
    }
    return Ov020_CountFittingSlotsOf(effect, 1 - effect->player) >= 2;
}
