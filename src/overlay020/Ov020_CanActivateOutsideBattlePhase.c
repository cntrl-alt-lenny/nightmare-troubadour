#include "game/ov020_effect.h"
#include "game/ov020_turn_view.h"

int Ov020_CanActivateOutsideBattlePhase(Ov020Effect *unusedEffect, Ov020Effect *unusedContext) {
    return data_ov020_0228204c.phase != 3;
}
