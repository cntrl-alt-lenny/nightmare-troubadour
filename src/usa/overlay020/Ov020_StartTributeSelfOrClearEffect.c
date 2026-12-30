#include "game/ov020_areas.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_leave_field.h"
#include "../game/ov020_queue.h"
#include "../game/ov020_start_effect.h"

int Ov020_StartTributeSelfOrClearEffect(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->category != OFF_FIELD_TRIGGER) {
        Ov020_TributeOwnSlot(effect->player, effect->slot);
    } else {
        Ov020_QueueRemoveSlotEffect(effect->player, PLAYER_EFFECTS, effect->id, 0);
    }
    return 1;
}
