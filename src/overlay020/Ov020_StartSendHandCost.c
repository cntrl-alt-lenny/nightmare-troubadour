#include "game/ov020_effect_steps.h"
#include "game/ov020_costs.h"
#include "game/ov020_request.h"
#include "game/ov020_start_effect.h"

int Ov020_StartSendHandCost(Ov020Effect *effect) {
    int n = func_ov020_021ed7c4(effect);

    if (n > 0) {
        Ov020_RequestSendHandAsCost(effect->player, n, 0, 0);
    }
    return 1;
}
