#include "../game/ov020_battle.h"
#include "../game/ov020_activation.h"

/* Before damage calculation, unless both battle sides are the same player: the effect's own
 * card must be in Defence Position. */
int Ov020_CanActivateDefenceBattleEvent(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->event == EVENT_BEFORE_CALCULATION) {
        if (BATTLE.player != BATTLE.other) {
            if (Ov020_GetSlot(effect->player, effect->slot)->battlePosition != 0) {
                return 1;
            }
        }
    }
    return 0;
}
