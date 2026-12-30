#include "../game/ov020_field.h"
#include "../game/ov020_turn.h"

/* In the Standby Phase of the other player's turn. */
int Ov020_CanActivateThunderOfRuler(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (TURN.turnPlayer == effect->player) {
        return 0;
    }
    return TURN.phase == STANDBY_PHASE;
}
