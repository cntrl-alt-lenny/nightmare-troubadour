#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_activation.h"

/* Once per turn, when either player has a card in the deck. */
int Ov020_CanActivateCardShuffle(Ov020Effect *effect, Ov020Effect *previous) {
    if (Ov020_CanActivateOncePerTurn(effect, previous) == 0) {
        return 0;
    }
    if (gOv020_Duel_DeckCount[effect->player & 1].value != 0) {
        return 1;
    }
    return gOv020_Duel_DeckCount[(1 - effect->player) & 1].value != 0;
}
