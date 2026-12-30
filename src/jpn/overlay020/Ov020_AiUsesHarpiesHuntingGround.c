#include "../game/ov020_effect.h"
#include "../game/ov020_player.h"

extern int func_ov020_021c11b0(int a);

int Ov020_AiUsesHarpiesHuntingGround(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    if (func_ov020_021c11b0(1 - effect->player) != 0) {
        return Ov020_GetSlot(effect->player, 10)->card.id == 0;
    }
    return 0;
}
