#include "game/ov020_field.h"
#include "game/ov020_activation.h"

int Ov020_CanActivateAppropriate(Ov020Effect *effect) {
    if (effect->event == EVENT_CARD_DRAWN) {
        if (effect->eventPlayer == effect->player) {
            return 0;
        }
        return DUEL.phase != DRAW_PHASE;
    }
    return 0;
}
