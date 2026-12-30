#include "../game/ov020_request_values.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_chain_state.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_request.h"

int Ov020_StartWallOfRevealingLight(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    int amount;
    switch (gOv020_Chain.startState) {
    case 0:
        Ov020_RequestNumber(self->player, self->id, 0);
        gOv020_Chain.startState++;
        return 0;
    case 1:
        amount = data_ov020_0228066c.replyValues[0] * 1000;
        Ov020_QueueLoseLifePointsAsCost(self->player, amount);
        Ov020_QueueSetSlotCounter(self->player, self->slot, amount);
        return 1;
    }
    return 0;
}
