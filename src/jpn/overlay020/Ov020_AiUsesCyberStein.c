#include "../game/ov020_effect.h"

extern int Ov020_CanStillEnterBattlePhase(int player);
extern int func_ov020_02230c04(int player);
extern int func_ov020_021c1c68(int player);
extern int Ov020_AiCompareBoards(int player);

int Ov020_AiUsesCyberStein(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    if (func_ov020_02230c04(effect->player) != 0) {
        if (func_ov020_021c1c68(1 - effect->player) == 0 ||
            Ov020_AiCompareBoards(effect->player) < 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}
