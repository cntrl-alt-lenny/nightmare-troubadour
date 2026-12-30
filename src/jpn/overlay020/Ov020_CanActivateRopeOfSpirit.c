#include "../game/ov020_effect.h"
#include "../game/ov020_player_fields.h"

extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Card_IsToken(int id);
extern int Card_IsMonster(int id);

int Ov020_CanActivateRopeOfSpirit(Ov020Effect *effect, Ov020Effect *context) {
    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (gOv020_Duel_DeckCount[effect->player & 1].value == 0) {
        return 0;
    }
    if (effect->event == 0x1b) {
        SlotDepartureEvent *details = &effect->departure;

        if (details->controller == effect->player && details->slot <= 4 &&
                details->skipCheck == 0 && details->countsAsDestroyed != 0 &&
                details->destination == 0xe) {
            int id = Ov020_GetCopyCardId(details->copy);

            if (Card_IsToken(id) != 0) {
                return 0;
            }
            return Card_IsMonster(id) != 0;
        }
    }
    return 0;
}
