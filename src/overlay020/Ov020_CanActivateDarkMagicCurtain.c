#include "game/ov020_effect.h"
#include "game/ov020_player_fields.h"

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect,
                                                      Ov020Effect *unusedContext);

int Ov020_CanActivateDarkMagicCurtain(Ov020Effect *effect, Ov020Effect *context) {
    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if ((Ov020_GetSlot(effect->player, 11)->flags >> 16) & 1) {
        return 0;
    }
    return gOv020_Duel_DeckCount[effect->player & 1].value != 0;
}
