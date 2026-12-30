#include "../game/ov020_effect.h"

extern int Ov020_CountInDeck(int player, int cardId);

int func_ov020_021f76f4(Ov020Effect *effect, Ov020Effect *unusedContext) {
    return Ov020_CountInDeck(effect->player, 0x13ea) != 0;
}
