#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int Ov020_StartRequireSameFaceUpCard(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_GetSlot(effect->player, effect->slot)->card.id == 0) {
        return -1;
    }
    return Ov020_GetSlot(effect->player, effect->slot)->faceUp != 0 ? 1 : -1;
}
