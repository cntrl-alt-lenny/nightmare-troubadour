#include "../game/ov020_prompt.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern void Ov020_QueueLoseLifePointsAsCost(int player, int amount);

int Ov020_StartOptionalPay2000(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = effect->player;

    if (gOv020_PlayerTypes[player] == 1) {
        return gOv020_Duel.players[player & 1].lifePoints >
            gOv020_Duel.players[(1 - player) & 1].lifePoints + 1000 ? 1 : -1;
    }
    switch (gOv020_Chain.startState) {
    case 0:
        Ov020_AskYesNo(0x1d);
        gOv020_Chain.startState++;
        break;
    case 1:
        if (data_ov020_0227fc6c.dialogResult == 0) {
            return -1;
        }
        Ov020_QueueLoseLifePointsAsCost(player, 2000);
        return 1;
    }
    return 0;
}
