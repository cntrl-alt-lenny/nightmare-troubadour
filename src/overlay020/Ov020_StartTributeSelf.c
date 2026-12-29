#include "game/ov020_effect_steps.h"
#include "game/ov020_leave_field.h"
#include "game/ov020_start_effect.h"

int Ov020_StartTributeSelf(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_TributeOwnSlot(effect->player, effect->slot);
    return 1;
}
