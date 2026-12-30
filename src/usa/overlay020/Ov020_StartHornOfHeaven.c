#include "../game/ov020_effect.h"
#include "../game/ov020_request.h"

/* Pack the two fields at offset 0x14 into separate bytes for Ov020_RequestTributeChoice. */
typedef unsigned short u16;
typedef unsigned char  u8;

int Ov020_StartHornOfHeaven(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    Ov020_RequestTributeChoice(self->player, (u16)((u8)self->eventPlayer | ((u8)self->eventSlot << 8)), 1);
    return 1;
}
