#include "../game/ov020_effect.h"
#include "../game/ov020_request.h"

/* Pack the player in the low byte and the slot in the high byte. */
typedef unsigned short u16;
int Ov020_StartTheLittleSwordsmanOfAile(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    unsigned char lo = self->player;
    unsigned char hi = self->slot;
    Ov020_RequestTributeChoice(self->player, (u16)(lo | (hi << 8)), 1);
    return 1;
}
