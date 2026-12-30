#include "game/ov020_effect_steps.h"
#include "game/ov020_choose_targets.h"
#include "game/ov020_resolve_moves.h"

/* The helper rechecks the first target and its slot test before attempting destruction. */
int Ov020_ResolveDestroyTarget(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    Ov020_TryDestroyFirstTarget(effect);
    return 0;
}
