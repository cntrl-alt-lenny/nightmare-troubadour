#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Card_IsMonster(int id);
extern int Card_IsNegationException12D3Or147E(int card);

int Ov020_CanActivateSolemnJudgment(Ov020Effect *effect, Ov020Effect *previous) {
    SlotDepartureEvent *event = &effect->departure;

    switch (effect->event) {
    case 0x1f:
    case 0x20:
    case 0x21:
        if (Ov020_GetSlot(event->controller, event->slot)->card.id != 0) {
            return 1;
        }
        break;
    }
    if (previous != 0) {
        if (Card_IsMonster(previous->id) != 0) {
            return 0;
        }
        if (previous->slot > 10) {
            return 0;
        }
        if (previous->category != 0) {
            return 0;
        }
        return Card_IsNegationException12D3Or147E(previous->id) == 0;
    }
    return 0;
}
