#include "../game/ov020_effect.h"

extern int func_ov020_021c7c78(int player);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateBookOfLife(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (func_ov020_021c7c78(effect->player) == 0) {
        return 0;
    }
    if (Ov020_CountListableCards(effect->player, effect->id, 0) == 0) {
        return 0;
    }
    return Ov020_CountListableCards(effect->player, effect->id, 1) != 0;
}
