#include "../game/ov020_duel.h"
#include "../game/ov020_effect.h"

extern int func_ov020_021bb9f0(int player, int slot);
extern int func_ov020_021c250c(int player, int cardId);

int Ov020_AiUsesWaveMotionCannon(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int count;

    if (effect->category == 0) {
        return 1;
    }
    count = func_ov020_021bb9f0(effect->player, effect->slot);
    if (gOv020_Duel.players[(1 - effect->player) & 1].lifePoints <= count * 1000) {
        return 1;
    }
    if (func_ov020_021c250c(effect->player, effect->id) > 1 && count >= 2) {
        return 1;
    }
    return 0;
}
