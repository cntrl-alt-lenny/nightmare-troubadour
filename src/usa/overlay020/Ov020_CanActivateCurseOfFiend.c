#include "../game/ov020_card_search.h"
#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CountMonsters(int player);

int Ov020_CanActivateCurseOfFiend(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (data_ov020_0227fc6c.phase != 1) {
        return 0;
    }
    if (data_ov020_0227fc6c.turnPlayer != effect->player) {
        return 0;
    }
    if (Ov020_FindInHand(effect->player, effect->copy) >= 0) {
        return 0;
    }
    if (Ov020_CountMonsters(effect->player) > 0) {
        return 1;
    }
    return Ov020_CountMonsters(1 - effect->player) > 0 ? 1 : 0;
}
