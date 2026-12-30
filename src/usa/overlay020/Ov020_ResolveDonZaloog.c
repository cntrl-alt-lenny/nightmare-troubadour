#include "../game/ov020_effect.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_request.h"

typedef unsigned short u16;

int Ov020_ResolveDonZaloog(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    switch (self->targets[2]) {
    case 1:
        Ov020_RequestRandomDiscard(1 - self->player, 1, 1);
        break;
    case 2:
        Ov020_SendDeckTopToGrave(1 - self->player, 2, 1);
        break;
    }
    return 0;
}
