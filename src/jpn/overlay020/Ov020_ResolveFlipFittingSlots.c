#include "../game/ov020_effect.h"
#include "../game/ov020_turn.h"

int Ov020_ResolveFlipFittingSlots(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int i;
    int player;
    int slot;

    for (i = 0; i < 2; i++) {
        player = TURN.turnPlayer ^ i;
        for (slot = 0; slot <= 10; slot++) {
            if (Ov020_EffectStillFitsSlot(effect, player, slot)) {
                Ov020_FlipCardByEffect(effect, player, slot, 1);
            }
        }
    }
    return 0;
}
