#include "../game/ov020_chain.h"
#include "../game/ov020_turn.h"
#include "../game/ov020_slot_effects.h"

/* Put the effect on the player chosen by Ov020_ChooseOpponent. It ends with that player's turn:
 * this turn if it is theirs, else the next one. */
int Ov020_ResolveMesmericControl(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = effect->targets[0] & 1;

    if (effect->effectNegated) {
        return 0;
    }
    Ov020_QueueAddPlayerEffect(player, effect->id, (u16)(((u8)(TURN.turnPlayer != player) << 4) | 1), 0);
    return 0;
}
