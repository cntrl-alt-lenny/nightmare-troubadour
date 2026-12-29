#include "game/ov020_effect.h"
#include "game/ov020_ai.h"
#include "game/ov020_costs.h"

int Ov020_AiWouldLinkLowerOwnLife(Ov020Effect *effect, Ov020Effect *previous) {
    int lifeChange[2];
    int player;

    if (previous == 0) {
        return 0;
    }
    Ov020_ComputeEffectLifePointChanges(previous, lifeChange);
    player = effect->player;
    return lifeChange[player] < 0;
}
