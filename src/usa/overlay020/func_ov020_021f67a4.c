#include "../game/ov020_effect.h"

extern int Ov020_CountListableCards(int player, int card, int filter);
extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);
extern int Ov020_CanSpecialSummon(int player);

int func_ov020_021f67a4(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
        return 0;
    }
    if (Ov020_CountTributableMonstersExcept(effect->player,
            (u16)((u8)effect->player | ((u8)effect->slot << 8))) == 0) {
        return 0;
    }
    return Ov020_CanSpecialSummon(effect->player) != 0;
}
