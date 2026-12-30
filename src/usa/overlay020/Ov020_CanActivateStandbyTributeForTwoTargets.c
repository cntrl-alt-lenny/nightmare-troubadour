#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);

int Ov020_CanActivateStandbyTributeForTwoTargets(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->player != data_ov020_0227fc6c.turnPlayer) {
        return 0;
    }
    if (data_ov020_0227fc6c.phase != 1) {
        return 0;
    }
    if (Ov020_GetSlot(effect->player, effect->slot)->faceUp == 0) {
        return 0;
    }
    if (Ov020_CanTribute(effect->player, effect->player, effect->slot) == 0) {
        return 0;
    }
    return Ov020_CountFittingSlots(effect) >= 2 ? 2 : 0;
}
