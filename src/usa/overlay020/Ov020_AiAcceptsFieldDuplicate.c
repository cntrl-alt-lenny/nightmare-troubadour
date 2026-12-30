#include "../game/ov020_effect.h"

extern int Ov020_CountSlotMatches(int player, int cardId);

int Ov020_AiAcceptsFieldDuplicate(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_CountSlotMatches(effect->player, effect->id) - (effect->slot <= 10) <= 0;
}
