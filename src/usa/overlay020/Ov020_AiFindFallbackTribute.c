#include "../game/ov020_ai_targets.h"

int Ov020_AiFindFallbackTribute(int player, int forSummon) {
    unsigned int mask = Ov020_AiGetTributeMask(player, forSummon);

    return Ov020_AiPickFallbackTributeFromMask(player, forSummon, mask);
}
