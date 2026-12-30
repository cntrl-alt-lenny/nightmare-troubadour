#include "game/ov020_turn_view.h"

int Ov020_CanActivateAFeintPlan(void) {
    return (unsigned int)data_ov020_0228204c.phase <= 3;
}
