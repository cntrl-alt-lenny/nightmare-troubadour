#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

extern int Ov020_CanStillEnterBattlePhase(int player);
extern int func_ov020_021bf788(int player, int slot, int mode);
extern int func_ov020_021c1c68(int player);

int Ov020_AiUsesGearGolemTheMovingFortress(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    if (func_ov020_021bf788(effect->player, effect->slot, 1) == 0) {
        return 0;
    }
    if (func_ov020_021c1c68(1 - effect->player) == 0) {
        return 0;
    }
    return gOv020_Duel.players[(1 - effect->player) & 1].lifePoints < 2000;
}
