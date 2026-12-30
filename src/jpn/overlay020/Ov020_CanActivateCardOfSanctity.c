#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CountHandExceptSource(Ov020Effect *effect, int player);

int Ov020_CanActivateCardOfSanctity(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int i;

    if (gOv020_Duel_DeckCount[effect->player & 1].value < 2) {
        return 0;
    }
    for (i = 0; i <= 10; i++) {
        if (Ov020_GetSlot(effect->player, i)->card.id != 0 &&
                effect->copy != Ov020_GetSlot(effect->player, i)->card.player +
                        Ov020_GetSlot(effect->player, i)->card.index * 2) {
            return 1;
        }
    }
    return Ov020_CountHandExceptSource(effect, effect->player) != 0 ? 1 : 0;
}
