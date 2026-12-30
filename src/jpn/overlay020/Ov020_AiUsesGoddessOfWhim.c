#include "../game/ov020_ai.h"
#include "../game/ov020_attack.h"

extern int func_ov020_021bf788(int player, int slot, int declaring);

int Ov020_AiUsesGoddessOfWhim(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    return func_ov020_021bf788(effect->player, effect->slot, 1) != 0;
}
