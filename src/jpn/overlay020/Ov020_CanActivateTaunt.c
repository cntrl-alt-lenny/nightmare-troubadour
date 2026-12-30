#include "../game/ov020_field.h"
#include "../game/ov020_turn.h"

/* In the first Main Phase of the other player's turn. */
int Ov020_CanActivateTaunt(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (TURN.turnPlayer != 1 - effect->player) {
        return 0;
    }
    return TURN.phase == MAIN_PHASE_1;
}
