#include "../game/ov020_field.h"
#include "../game/ov020_turn.h"

/* In the player's own turn, up to the Battle Phase. */
int Ov020_CanActivateMeteorain(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (TURN.turnPlayer != effect->player) {
        return 0;
    }
    return (u32)TURN.phase <= BATTLE_PHASE;
}
