#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"
#include "../game/ov020_activation.h"

int Ov020_CanActivateRoyalMagicalLibrary(Ov020Effect *effect, Ov020Effect *previous) {
    u32 deckCount = gOv020_Duel_DeckCount[effect->player & 1].value;

    if (deckCount < 1) {
        return 0;
    }
    return Ov020_CanActivateSpendOwnSpellCounters(effect, previous);
}
