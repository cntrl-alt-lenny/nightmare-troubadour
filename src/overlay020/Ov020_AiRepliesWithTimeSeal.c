#include "game/ov020_ai.h"
#include "game/ov020_turn.h"

int Ov020_AiRepliesWithTimeSeal(Ov020Effect *effect) {
    return TURN.turnPlayer == effect->player;
}
