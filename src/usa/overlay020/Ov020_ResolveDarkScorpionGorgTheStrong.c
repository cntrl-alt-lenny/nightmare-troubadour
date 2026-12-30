#include "../game/ov020_effect.h"
#include "../game/ov020_piles.h"
#include "../game/ov020_resolve_moves.h"

typedef unsigned short u16;
int Ov020_ResolveDarkScorpionGorgTheStrong(Ov020Effect *self, Ov020Effect *arg) {
    switch (self->targets[2]) {
    case 1:
        return Ov020_ResolveReturnTargetToDeck(self, arg);
    case 2:
        Ov020_SendDeckTopToGrave(1 - self->player, 1, 1);
        break;
    }
    return 0;
}
