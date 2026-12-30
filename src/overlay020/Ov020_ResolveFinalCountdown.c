#include "game/ov020_effect.h"
#include "game/ov020_slot_effects.h"
#include "game/ov020_areas.h"
#include "game/ov020_turn.h"
#include "game/ov020_effect_steps.h"

/* Keep the original starting turn if the countdown is already running. */
int Ov020_ResolveFinalCountdown(Ov020Effect *effect) {
    if (Ov020_SlotHasEffect(effect->player, PLAYER_EFFECTS, effect->id) == 0) {
        Ov020_QueueAddPlayerEffect(effect->player, effect->id, 5, (u16)TURN.turnCount);
    }
    return 0;
}
