/* Ov020_ResolveCliffTheTrapRemover: targets[2] keeps the option that the player chose, counted
 * from 1: destroy the target, or send two cards from the opponent's Deck to the Grave. */
#include "../game/ov020_effect.h"
#include "../game/ov020_choose_targets.h"
#include "../game/ov020_piles.h"

int Ov020_ResolveCliffTheTrapRemover(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    switch (effect->targets[2]) {
    case 1:
        Ov020_TryDestroyFirstTarget(effect);
        break;
    case 2:
        Ov020_SendDeckTopToGrave(1 - effect->player, 2, 1);
        break;
    }
    return 0;
}
