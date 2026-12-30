#include "../game/ov020_effect.h"

extern void Ov020_SendDeckTopToGrave(int player, int count, int opposingEffect);

int func_ov020_0220ddb4(Ov020Effect *self, Ov020Effect *unusedPrevious) {
    Ov020_SendDeckTopToGrave(1 - self->player, 1, 1);
    return 0;
}
