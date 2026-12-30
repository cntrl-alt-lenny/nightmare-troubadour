#include "../game/ov020_player_fields.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_summon.h"

/* Turns a monster in defence position to attack position, face up if it was face down. */
int Ov020_ResolveStopDefense(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int target;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov020_IsTargetStillThere(effect, 0, &target) != 0) {
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (Ov020_GetSlot(player, slot)->battlePosition != 0) {
            if (Ov020_GetSlot(player, slot)->faceUp != 0) {
                Ov020_TryChangePosition(effect, player, slot, 0, 1);
            } else {
                Ov020_TryChangePosition(effect, player, slot, 1, 1);
            }
        }
    }
    return 0;
}
