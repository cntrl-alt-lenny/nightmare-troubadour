#include "../game/ov020_effect.h"

extern int Ov020_GetCopyCardId(int copy);
extern int Card_IsMonster(int id);

int Ov020_CanActivateShinatoKingOfAHigherPlane(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->event == 0x16) {
        SlotDepartureEvent *details = &effect->departure;

        if (details->controller == effect->player) {
            return 0;
        }
        if (details->battlePosition == 0) {
            return 0;
        }
        if (details->destination != 0xe) {
            return 0;
        }
        return Card_IsMonster(Ov020_GetCopyCardId(details->copy)) != 0;
    }
    return 0;
}
