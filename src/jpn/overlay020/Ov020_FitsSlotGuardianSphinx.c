/* Ov020_FitsSlotGuardianSphinx: opponent + idx guards, reject if Ov020_IsSlotUnaffectedByEffect
 * holds, else report whether the slot's card.id is set. */
#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

int Ov020_FitsSlotGuardianSphinx(Ov020Effect *effect, int player, int idx) {
    Ov020Slot *sr;
    if (player == effect->player)
        return 0;
    if (idx >= 5)
        return 0;
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, idx) != 0)
        return 0;
    sr = Ov020_GetSlot(player, idx);
    return sr->card.id != 0;
}
