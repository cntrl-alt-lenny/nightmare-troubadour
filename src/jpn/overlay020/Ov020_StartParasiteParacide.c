#include "../game/ov020_effect.h"
#include "game/ov020_areas.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_queue.h"

/* Clears the player effect that Parasite Paracide recorded for this copy; its node stays in the
 * chain. */
int Ov020_StartParasiteParacide(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_QueueUpdateEffectNodeToClear(effect->player, PLAYER_EFFECTS, PARASITE_PARACIDE,
            effect->copy);
    return 1;
}
