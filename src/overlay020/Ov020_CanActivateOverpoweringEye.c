#include "game/ov020_field.h"
#include "game/ov020_turn.h"
#include "game/ov020_effect.h"
#include "game/card_ids.h"
#include "game/ov020_field_counts.h"

int Ov020_CanActivateOverpoweringEye(Ov020Effect *effect) {
    if (TURN.phase != MAIN_PHASE_1) {
        return 0;
    }
    return func_ov020_021bcadc(1 - effect->player, RING_OF_MAGNETISM) == 0;
}
