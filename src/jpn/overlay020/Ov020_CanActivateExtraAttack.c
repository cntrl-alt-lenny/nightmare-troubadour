#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_SlotHasEffectKind(int player, int slot, int effectId, int kind);
extern int Ov020_CanActivateOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedContext);

int Ov020_CanActivateExtraAttack(Ov020Effect *effect, Ov020Effect *context) {
    if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.index * 2 +
            Ov020_GetSlot(effect->player, effect->slot)->card.player) {
        return 0;
    }
    if (Ov020_SlotHasEffectKind(effect->player, effect->slot, effect->id, 2) != 0) {
        return 0;
    }
    if ((Ov020_GetSlot(effect->player, effect->slot)->flags >> 22) & 1) {
        return 0;
    }
    return Ov020_CanActivateOncePerTurn(effect, context);
}
