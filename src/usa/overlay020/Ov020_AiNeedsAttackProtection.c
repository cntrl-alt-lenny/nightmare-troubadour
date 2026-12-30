#include "../game/ov020_effect.h"

extern int Ov020_CountSlotMatches(int player, int cardId);
extern int Ov020_AiCompareBoards(int player);

int Ov020_AiNeedsAttackProtection(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int count;

    count = Ov020_CountSlotMatches(effect->player, 0x187c) +
            (Ov020_CountSlotMatches(effect->player, 0x1102) +
             Ov020_CountSlotMatches(effect->player, 0x1400));
    count -= (effect->slot <= 10);
    if (count > 0) {
        return 0;
    }
    return Ov020_AiCompareBoards(effect->player) < 0;
}
