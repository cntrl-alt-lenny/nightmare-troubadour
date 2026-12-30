#include "../game/ov020_ai.h"
#include "../game/ov020_turn.h"

/* Shared by Jar of Greed, Corpse of Yata-Garasu, Time Seal. */
int Ov020_AiRepliesWithTimeSeal(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return TURN.turnPlayer == effect->player;
}
