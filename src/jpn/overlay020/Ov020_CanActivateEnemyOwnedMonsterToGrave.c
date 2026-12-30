#include "../game/ov020_effect.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
} Ov020CardWord;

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
