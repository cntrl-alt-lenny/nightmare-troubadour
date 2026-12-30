#include "../game/ov020_field.h"
#include "../game/ov020_turn.h"
#include "../game/ov020_activation_summon.h"

int Ov020_CanActivateEmbodimentOfApophis(Ov020Effect *effect, Ov020Effect *previous) {
    if (TURN.phase != MAIN_PHASE_1 && TURN.phase != MAIN_PHASE_2) {
        return 0;
    }
    return func_ov020_021f4380(effect, previous);
}
