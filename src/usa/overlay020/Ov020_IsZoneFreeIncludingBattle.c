#include "../game/ov020_field.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_slot_stats.h"

/* While a battle is worked out, the zones of the attacker and the target still count as taken: their cards
 * are in the saved slots. */
int Ov020_IsZoneFreeIncludingBattle(int player, int slot) {
    if (Ov020_GetSlot(player, slot)->card.id) {
        return 0;
    }
    if (DUEL.flags & 1) {
        if (player == BATTLE.player && slot == BATTLE.slot) {
            if (BATTLE.savedSlots[0].card.id) {
                return 0;
            }
        }
        if (player == BATTLE.other && slot == BATTLE.otherSlot) {
            if (BATTLE.savedSlots[1].card.id) {
                return 0;
            }
        }
    }
    return Ov020_IsZoneUsable(player, slot) != 0;
}
