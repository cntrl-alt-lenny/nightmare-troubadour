#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern u32 Card_GetType(int id);
extern void Ov020_DisableSlotCopyAndShowNegation(int player, int area, int copy);
extern int func_ov020_021d5748(Ov020Effect *effect, int player, int slot);

int Ov020_ResolveSolemnJudgment(Ov020Effect *effect, Ov020Effect *previous) {
    SlotDepartureEvent *summon = &effect->departure;

    if (effect->effectNegated) {
        return 0;
    }
    if (previous != 0) {
        switch (Card_GetType(previous->id)) {
        case 0x16:
        case 0x17:
            Ov020_DisableSlotCopyAndShowNegation(previous->player, previous->slot, previous->copy);
            previous->activationNegated = 1;
            previous->effectNegated = previous->activationNegated;
            previous->sendToGrave = previous->effectNegated;
            func_ov020_021d5748(effect, previous->player, previous->slot);
            return 0;
        }
    }
    switch (effect->event) {
    case 0x1f:
    case 0x20:
    case 0x21:
        if (Ov020_GetSlot(summon->controller, summon->slot)->card.id != 0) {
            Ov020_DisableSlotCopyAndShowNegation(summon->controller, summon->slot, summon->copy);
            func_ov020_021d5748(effect, summon->controller, summon->slot);
        }
        break;
    }
    return 0;
}
