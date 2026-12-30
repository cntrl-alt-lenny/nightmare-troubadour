#include "../game/ov020_duel.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_field_counts.h"

/* While a battle is worked out, the attacker and the target are in the saved slots. */
int Ov020_CountMonstersIncludingBattle(int player) {
    int count = Ov020_CountMonsters(player);

    if (!(gOv020_Duel.flags & 1)) {
        return count;
    }
    if (player == BATTLE.player && BATTLE.savedSlots[0].card.id != 0) {
        count++;
    }
    if (player != BATTLE.other) {
        return count;
    }
    if (BATTLE.savedSlots[1].card.id != 0) {
        count++;
    }
    return count;
}
