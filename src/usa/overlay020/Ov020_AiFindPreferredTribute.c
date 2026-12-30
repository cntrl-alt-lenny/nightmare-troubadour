#include "../game/ov020_ai_targets.h"

int Ov020_AiFindPreferredTribute(int player, int forSummon) {
    unsigned int mask = Ov020_AiGetTributeMask(player, forSummon);

    return Ov020_AiPickPreferredTributeFromMask(player, forSummon, mask);
}
