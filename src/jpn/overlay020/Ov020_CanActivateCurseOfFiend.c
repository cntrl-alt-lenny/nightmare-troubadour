#include "../game/ov020_card_search.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

extern int func_ov020_021c1c68(int player);

int Ov020_CanActivateCurseOfFiend(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (data_ov020_0227f9cc.phase != 1) {
        return 0;
    }
    if (data_ov020_0227f9cc.turnPlayer != effect->player) {
        return 0;
    }
    if (Ov020_FindInHand(effect->player, effect->copy) >= 0) {
        return 0;
    }
    if (func_ov020_021c1c68(effect->player) > 0) {
        return 1;
    }
    return func_ov020_021c1c68(1 - effect->player) > 0 ? 1 : 0;
}
