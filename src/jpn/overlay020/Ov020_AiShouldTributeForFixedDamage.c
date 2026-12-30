#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

extern int func_ov020_021c1c68(int player);
extern int Ov020_AiFindPreferredTribute(int player, int forSummon);

int Ov020_AiShouldTributeForFixedDamage(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = effect->player;

    if (gOv020_Duel.players[(1 - player) & 1].lifePoints <= func_ov020_021c1c68(player) * 500) {
        return 1;
    }
    return Ov020_AiFindPreferredTribute(player, 0) >= 0;
}
