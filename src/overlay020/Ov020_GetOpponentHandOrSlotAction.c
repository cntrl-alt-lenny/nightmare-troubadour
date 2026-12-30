#include "game/ov020_areas.h"
#include "game/ov020_battle.h"
#include "game/ov020_chain.h"
#include "game/ov020_selection.h"

/* Selection filter: any opposing hand card, or an opposing field card the current effect fits. */
int Ov020_GetOpponentHandOrSlotAction(int player, int area, int index) {
    Ov020Effect *effect = EFFECTS.effect;

    if (player != effect->player) {
        if (area == HAND) {
            return PICK_TARGET_MASK;
        }
        if (area <= FIELD_SLOT) {
            if (Ov020_EffectStillFitsSlot(effect, player, area + index) != 0) {
                return PICK_TARGET_MASK;
            }
        }
    }
    return 0;
}
