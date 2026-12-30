#include "../game/ov020_player_fields.h"
#include "../game/ov020_list_actions.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_effect_steps.h"

/* The player's deck must hold as many cards as the hand without this card. With no other card in
 * hand, the opponent must have one. */
int Ov020_CanActivateCardDestruction(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int otherCards = Ov020_CountHandExceptSource(effect, effect->player);

    if (gOv020_Duel_DeckCount[effect->player & 1].value < (u32)otherCards) {
        return 0;
    }
    if (otherCards == 0 && gOv020_HandCounts[(1 - effect->player) & 1].value == 0) {
        return 0;
    }
    return 1;
}
