#include "game/ov020_field.h"
#include "game/ov020_ai_cards.h"
#include "game/ov020_turn.h"
#include "game/ov020_battle.h"
#include "game/ov020_selection.h"
#include "game/ov020_slot_stats.h"

int Ov020_FilterControlExchangeMonster(int player,int area, int index) {
    int slot = area + index;
    if (player != DUEL.requestPlayer) {
        return 0;
    }
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->card.id == 0) {
        return 0;
    }
    if (Ov020_CanChangeControl(player, slot, CREATURE_SWAP) == 0) {
        return 0;
    }
    if (Ov020_IsUnaffectedBySpell(player, slot, player != DUEL.requestValues[1]) != 0) {
        return 0;
    }
    return PICK_TARGET_MASK;
}
