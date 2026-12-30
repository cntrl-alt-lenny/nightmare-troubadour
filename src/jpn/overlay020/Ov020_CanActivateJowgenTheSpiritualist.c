#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CountActiveCards(int id);

int Ov020_CanActivateJowgenTheSpiritualist(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (gOv020_HandCounts[effect->player & 1].value == 0) {
        return 0;
    }
    return Ov020_CountActiveCards(0x1332) <= 0;
}
