#include "../game/ov020_slot_effects.h"
#include "../game/ov020_start_effect.h"

int Ov020_StartOptionalGraveReturnWithMark(Ov020Effect *effect, Ov020Effect *previous) {
    int r = Ov020_StartOptionalActivation(effect, previous);

    if (r < 0) {
        Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
    }
    return r;
}
