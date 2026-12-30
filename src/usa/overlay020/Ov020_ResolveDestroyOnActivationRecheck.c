#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_RunCanActivateTest(Ov020Effect *effect, Ov020Effect *context);
extern int Ov020_DestroySlot(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveDestroyOnActivationRecheck(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player
                        + (Ov020_GetSlot(effect->player, effect->slot)->card.index << 1)) {
        return 0;
    }
    if (Ov020_GetSlot(effect->player, effect->slot)->faceUp == 0) {
        return 0;
    }
    if (Ov020_RunCanActivateTest(effect, previous) == 0) {
        return 0;
    }
    Ov020_DestroySlot(effect, effect->detail.player, effect->detail.slot);
    return 0;
}
