#include "../game/ov020_effect.h"
#include "../game/ov020_duel.h"

extern int Ov020_AiRateLifeGain(int player);

int Ov020_AiRepliesWithSebeksBlessing(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    u16 *amount = &effect->stats[0];

    if (Ov020_AiRateLifeGain(effect->player) >= 2) {
        return 1;
    }
    if (gOv020_Duel.players[effect->player & 1].lifePoints <= 1000 || *amount >= 1500) {
        return 1;
    }
    return 0;
}
