#include "../game/ov020_effect.h"

extern int Ov020_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown, int includeFieldZone);

int Ov020_AiHasPriorityOpposingBackRow(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_CountSpellsAndTrapsWithFilters(1 - effect->player, 1, 0, 1) > 0;
}
