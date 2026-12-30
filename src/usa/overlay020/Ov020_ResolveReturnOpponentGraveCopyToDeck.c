#include "../game/ov020_effect.h"

extern int Ov020_FindInGrave(int player, int idx);
extern void Ov020_QueueMoveCopyGraveToDeck(int player, int copy, int flag);

int Ov020_ResolveReturnOpponentGraveCopyToDeck(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (effect->event == 0x16) {
        SlotDepartureEvent *details = &effect->departure;

        if (Ov020_FindInGrave(1 - effect->player, details->copy) >= 0) {
            Ov020_QueueMoveCopyGraveToDeck(1 - effect->player, details->copy, 1);
        }
    }
    return 0;
}
