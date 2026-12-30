#include "../game/ov020_ai.h"
#include "../game/ov020_ai_targets.h"

int Ov020_AiUsesExchange(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_AiFindExchangeCard(1 - effect->player) >= 0;
}
