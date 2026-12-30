#include "../game/ov020_player_fields.h"
#include "../game/ov020_field.h"

int Ov020_CanActivateMindWipe(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int handCount = gOv020_HandCounts[(1 - effect->player) & 1].value;
    int allowed = 0;

    if (handCount == 0) {
        return allowed;
    }
    if ((unsigned)handCount <= 3) {
        allowed = 1;
    }
    return allowed;
}
