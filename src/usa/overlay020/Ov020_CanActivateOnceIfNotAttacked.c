#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CanActivateOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedContext);

int Ov020_CanActivateOnceIfNotAttacked(Ov020Effect *effect, Ov020Effect *previous) {
    if (((Ov020_GetSlot(effect->player, effect->slot)->flags >> 21) & 1)
            + ((Ov020_GetSlot(effect->player, effect->slot)->flags >> 22) & 1) != 0) {
        return 0;
    }
    return Ov020_CanActivateOncePerTurn(effect, previous);
}
