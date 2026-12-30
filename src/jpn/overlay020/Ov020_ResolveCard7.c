#include "../game/ov020_chain.h"
#include "../game/ov020_field_counts.h"
#include "../game/ov020_leave_field.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_resolve.h"

int Ov020_ResolveCard7(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->category == 2) {
        return Ov020_ResolveLifePointChanges(effect, previous);
    }
    if (effect->effectNegated != 0) {
        return 0;
    }
    if (Ov020_CountFaceUpCardsOfExcept(effect->player, effect->id, effect->slot) >= 2) {
        Ov020_QueueEffectDraw(effect->player, 3);
        Ov020_DestroySlots(effect, Ov020_GetFittingSlots(effect));
    }
    return 0;
}
