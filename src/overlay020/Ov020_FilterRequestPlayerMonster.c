#include "game/ov020_areas.h"
#include "game/ov020_turn.h"
#include "game/ov020_battle.h"
#include "game/ov020_selection.h"

int Ov020_FilterRequestPlayerMonster(int player, int area, int index) {
    int slot;
    slot = area + index;
    if (player != TURN.requestPlayer) {
        return 0;
    }
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    return Ov020_GetSlot(player, slot)->card.id ? PICK_TARGET_MASK : 0;
}
