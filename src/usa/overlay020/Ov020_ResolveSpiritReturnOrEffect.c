#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_ReturnSlotToHand(Ov020Effect *effect, int player, int slot);
extern int Ov020_ResolveApplyOpposingPlayerEffectByTurn(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_ResolveDrawCards(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_ResolveChangeFittingTargetPosition(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_ResolveLifePointChanges(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_ResolveDestroyFittingSlots(Ov020Effect *effect, Ov020Effect *previous);
extern int Ov020_ResolveSetTargetFaceDownDefence(Ov020Effect *effect, Ov020Effect *previous);

int Ov020_ResolveSpiritReturnOrEffect(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->category == 1 && effect->event == 5) {
        if (effect->copy != Ov020_GetSlot(effect->player, effect->slot)->card.player +
                                (Ov020_GetSlot(effect->player, effect->slot)->card.index << 1)) {
            return 0;
        }
        Ov020_ReturnSlotToHand(effect, effect->player, effect->slot);
        return 0;
    }
    switch (effect->id) {
    case 0x14ff:
        return Ov020_ResolveApplyOpposingPlayerEffectByTurn(effect, previous);
    case 0x1501:
        return Ov020_ResolveDrawCards(effect, previous);
    case 0x1503:
        return Ov020_ResolveChangeFittingTargetPosition(effect, previous);
    case 0x1506:
        return Ov020_ResolveLifePointChanges(effect, previous);
    case 0x1526:
        return Ov020_ResolveDestroyFittingSlots(effect, previous);
    case 0x1694:
        return Ov020_ResolveSetTargetFaceDownDefence(effect, previous);
    }
    return 0;
}
