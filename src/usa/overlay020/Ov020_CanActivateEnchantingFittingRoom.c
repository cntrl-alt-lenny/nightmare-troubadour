#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"
#include "../game/ov020_activation_summon.h"

int Ov020_CanActivateEnchantingFittingRoom(Ov020Effect *effect, Ov020Effect *previous) {
    u32 deckCount = gOv020_Duel_DeckCount[effect->player & 1].value;

    if (deckCount < 4) {
        return 0;
    }
    return Ov020_CanActivateSpecialSummonWithFreeZone(effect, previous);
}
