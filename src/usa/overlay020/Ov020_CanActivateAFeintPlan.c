#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

int Ov020_CanActivateAFeintPlan(Ov020Effect *unusedEffect, Ov020Effect *unusedContext) {
    return (unsigned int)data_ov020_0227fc6c.phase <= 3;
}
