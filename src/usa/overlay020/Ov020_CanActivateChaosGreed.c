#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

int Ov020_CanActivateChaosGreed(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int result = 0;
    int ready = 0;
    int player = effect->player & 1;

    if (gOv020_RemovedCounts[player].value >= 4 && gOv020_Duel_GraveCount[player].value == 0) {
        ready = 1;
    }
    if (ready && gOv020_Duel_DeckCount[player].value >= 2) {
        result = 1;
    }
    return result;
}
