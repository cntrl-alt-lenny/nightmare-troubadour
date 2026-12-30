#include "../game/ov020_turn.h"
#include "../game/ov020_activation.h"

/* 2: a counter can be moved now. 3: only the card itself can be played. func_ov020_022293b0
 * accepts both without looking for a target. */
int Ov020_CanActivatePitchBlackPowerStone(Ov020Effect *effect, Ov020Effect *context) {
    if (TURN.turnPlayer == effect->player) {
        if (Ov020_CanActivateOncePerTurn(effect, context) != 0) {
            if (Ov020_CountFittingSlots(effect) != 0) {
                return 2;
            }
        }
    }
    if (effect->category == 0) {
        return 3;
    }
    return 0;
}
