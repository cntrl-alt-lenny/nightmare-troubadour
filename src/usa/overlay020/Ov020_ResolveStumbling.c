#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_TryChangePosition(Ov020Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);

int Ov020_ResolveStumbling(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    SlotDepartureEvent *event = &effect->departure;

    if (effect->departure.copy == Ov020_GetSlot(event->controller, event->slot)->card.player
                    + Ov020_GetSlot(event->controller, event->slot)->card.index * 2 &&
            Ov020_GetSlot(event->controller, event->slot)->faceUp != 0 &&
            Ov020_GetSlot(event->controller, event->slot)->battlePosition == 0) {
        Ov020_TryChangePosition(effect, event->controller, event->slot, 0, 0);
    }
    return 0;
}
