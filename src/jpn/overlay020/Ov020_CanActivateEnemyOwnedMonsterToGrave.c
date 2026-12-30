#include "../game/ov020_effect.h"
#include "../game/ov020_card_word.h"

extern void *Ov020_GetCardWordByCopy(int copy);
extern int Card_IsMonster(int id);

int Ov020_CanActivateEnemyOwnedMonsterToGrave(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (effect->event == 0x16) {
        SlotDepartureEvent *details = &effect->departure;
        Ov020CardWord *card = Ov020_GetCardWordByCopy(details->copy);

        if (card == 0) {
            return 0;
        }
        if (details->controller == effect->player) {
            return 0;
        }
        if (card->player != 1 - effect->player) {
            return 0;
        }
        if (details->destination != 0xe) {
            return 0;
        }
        return Card_IsMonster(card->id) != 0;
    }
    return 0;
}
