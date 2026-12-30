#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

int Ov020_AiUsesALegendaryOcean(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (Ov020_GetSlot(effect->player, 10)->card.id == 0x10f4) {
        return 1;
    }
    return Ov020_GetSlot(effect->player, 10)->card.id == 0;
}
