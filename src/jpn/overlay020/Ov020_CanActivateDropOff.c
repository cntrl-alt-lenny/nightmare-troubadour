#include "../game/ov020_event_detail.h"
#include "../game/ov020_turn.h"

int Ov020_CanActivateDropOff(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int player = effect->player;

    if (TURN.turnPlayer != 1 - player) {
        return 0;
    }
    if (effect->event == EVENT_CARD_DRAWN) {
        return effect->detail.draw.hasReason == 0;
    }
    return 0;
}
