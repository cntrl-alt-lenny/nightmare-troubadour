#include "../game/ov020_costs.h"
#include "../game/ov020_request.h"
#include "../game/ov020_start_effect.h"

int Ov020_StartSendHandCost(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int n = func_ov020_021eb500(effect);

    if (n > 0) {
        Ov020_RequestSendHandAsCost(effect->player, n, 0, 0);
    }
    return 1;
}
