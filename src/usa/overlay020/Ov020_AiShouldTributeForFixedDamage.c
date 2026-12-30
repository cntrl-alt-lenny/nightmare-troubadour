#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

extern int Ov020_CountMonsters(int player);
extern int Ov020_AiFindPreferredTribute(int player, int forSummon);

int Ov020_AiShouldTributeForFixedDamage(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int player = effect->player;

    if (gOv020_Duel.players[(1 - player) & 1].lifePoints <= Ov020_CountMonsters(player) * 500) {
        return 1;
    }
    return Ov020_AiFindPreferredTribute(player, 0) >= 0;
}
