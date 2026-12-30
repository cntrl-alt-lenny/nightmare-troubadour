#include "../game/ov020_turn_view.h"
#include "../game/ov020_field.h"
#include "../game/ov020_activation.h"

int Ov020_CanActivateAppropriate(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->event == EVENT_CARD_DRAWN) {
        if (effect->eventPlayer == effect->player) {
            return 0;
        }
        return data_ov020_0227f9cc.phase != DRAW_PHASE;
    }
    return 0;
}
