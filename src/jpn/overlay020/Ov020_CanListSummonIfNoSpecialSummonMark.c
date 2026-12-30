#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int Ov020_CanSpecialSummon(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanListSummonIfNoSpecialSummonMark(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if ((Ov020_GetSlot(effect->player, effect->slot)->flags >> 17) & 1) {
        return 0;
    }
    return Ov020_CountListableCards(effect->player, effect->id, 0) > 0 ? 1 : 0;
}
