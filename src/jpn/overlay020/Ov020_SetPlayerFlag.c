#include "../game/ov020_player_fields.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel.h"

#define PLAYER_FLAGS(player) (Ov020_GetSlot(player, PLAYER_EFFECTS)->flags)

void Ov020_SetPlayerFlag(int player, int bit, int enabled) {
    if (enabled != 0) {
        PLAYER_FLAGS(player) |= 1 << bit;
    } else {
        PLAYER_FLAGS(player) &= ~(1 << bit);
    }
}
