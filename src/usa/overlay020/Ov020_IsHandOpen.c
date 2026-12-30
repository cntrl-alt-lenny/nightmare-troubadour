#include "game/ov020_areas.h"
#include "../game/ov020_player.h"

int Ov020_IsHandOpen(int player) {
    return (Ov020_GetSlot(player, PLAYER_EFFECTS)->flags >> 1) & 1;
}
