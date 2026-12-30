#include "../game/ov020_effect.h"

/* Bits 6 to 11 hold the event number. */

int Ov020_CanActivateArmoredGlass(Ov020Effect *p, Ov020Effect *unusedContext) {
    return (((unsigned int)p->locationFlags << 20) >> 26) == 0x18;
}
