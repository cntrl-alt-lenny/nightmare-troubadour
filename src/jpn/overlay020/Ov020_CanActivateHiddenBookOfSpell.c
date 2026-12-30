#include "../game/ov020_effect.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_turn.h"

int Ov020_CanActivateHiddenBookOfSpell(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (TURN.turnPlayer != effect->player) {
        return 0;
    }
    return Ov020_CountListableCards(effect->player, effect->id, 0) >= 2;
}
