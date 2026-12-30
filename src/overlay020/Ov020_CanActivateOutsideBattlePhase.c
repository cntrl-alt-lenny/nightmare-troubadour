#include "game/ov020_turn_view.h"

int Ov020_CanActivateOutsideBattlePhase(void) {
    return data_ov020_0228204c.phase != 3;
}
