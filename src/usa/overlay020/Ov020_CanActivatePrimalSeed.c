#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CountFaceUpCards(int cardId);

int Ov020_CanActivatePrimalSeed(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (gOv020_RemovedCounts[effect->player & 1].value < 2) {
        return 0;
    }
    if (Ov020_CountFaceUpCards(0x16cb) != 0 || Ov020_CountFaceUpCards(0x16e4) != 0) {
        return 1;
    }
    return 0;
}
