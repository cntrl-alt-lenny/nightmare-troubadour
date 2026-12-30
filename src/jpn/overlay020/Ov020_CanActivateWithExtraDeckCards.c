#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

int Ov020_CanActivateWithExtraDeckCards(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return gOv020_ExtraCounts[effect->player & 1].value != 0;
}
