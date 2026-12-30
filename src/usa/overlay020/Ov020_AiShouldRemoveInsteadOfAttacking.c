#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_AiCountPriorityMonsterTargets(Ov020Effect *effect, int player, int unused);
extern int Ov020_CanStillEnterBattlePhase(int player);
extern int func_ov020_02246e3c(int player, int slot);

int Ov020_AiShouldRemoveInsteadOfAttacking(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (!Ov020_CountFittingSlotsOf(effect, 1 - effect->player)) {
        return 0;
    }
    if (data_ov020_0227fc6c.phase == 4) {
        return 1;
    }
    if (Ov020_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 0)) {
        return 1;
    }
    if (!Ov020_CanStillEnterBattlePhase(effect->player)) {
        return 1;
    }
    if (!func_ov020_02246e3c(effect->player, 0)) {
        return 1;
    }
    return 0;
}
