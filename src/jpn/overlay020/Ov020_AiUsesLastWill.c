#include "../game/ov020_effect.h"
#include "game/ov020_areas.h"
#include "../game/ov020_player.h"

int Ov020_AiUsesLastWill(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return (Ov020_GetSlot(effect->player, PLAYER_EFFECTS)->flags >> 24) & 1;
}
