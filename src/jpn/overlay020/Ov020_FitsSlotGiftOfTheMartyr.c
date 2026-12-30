#include "game/ov020_areas.h"
#include "../game/ov020_chain.h"
#include "../game/ov020_target_monster.h"

/* targets[1] holds the id of the monster sent as the cost. Before it is sent, a monster fits if
 * another one is left to target; afterwards this tests the target. */
int Ov020_FitsSlotGiftOfTheMartyr(Ov020Effect *effect, int player, int slot) {
    int i;
    if (effect->targets[1] != 0) {
        return Ov020_FitsSlotOwnFaceUpMonsterTarget(effect, player, slot);
    }
    if (Ov020_FitsSlotOwnTokenOrSendableMonster(effect, player, slot) != 0) {
        for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
            if (slot == i) {
                continue;
            }
            if (Ov020_FitsSlotOwnFaceUpMonsterTarget(effect, player, i) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
