#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"

extern int func_ov020_021ec9a0(Ov020Effect *effect);
extern int func_ov020_021e7ed4(Ov020Effect *effect, Ov020Effect *unusedPrevious);
extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);

int func_ov020_021e99cc(Ov020Effect *effect, Ov020Effect *previous) {
    int result;

    if (gOv020_Chain.startState == 0 && func_ov020_021ec9a0(effect) != 0) {
        Ov020_ShowPrompt(effect->player, 0x107);
        return -1;
    }
    result = func_ov020_021e7ed4(effect, previous);
    if (result == 1 && effect->targets[2] == 2) {
        effect->targets[0] = gOv020_Duel.players[effect->player & 1].lifePoints - 1;
        Ov020_QueueLoseLifePointsAsCost(effect->player,
            gOv020_Duel.players[effect->player & 1].lifePoints - 1);
    }
    return result;
}
