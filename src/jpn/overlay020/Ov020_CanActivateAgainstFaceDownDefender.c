#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_activation.h"

/* An attack on a face-down monster in Defense Position. */
int Ov020_CanActivateAgainstFaceDownDefender(Ov020Effect *unusedEffect,
    Ov020Effect *unusedContext) {

    if (BATTLE.direct != 0) {
        return 0;
    }
    if (Ov020_GetSlot(BATTLE.other, BATTLE.otherSlot)->faceUp != 0) {
        return 0;
    }
    return Ov020_GetSlot(BATTLE.other, BATTLE.otherSlot)->battlePosition != 0;
}
