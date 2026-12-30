#include "../game/ov020_ai.h"
#include "../game/ov020_prediction.h"

/* Shared by Hammer Shot, Final Destiny. */
int Ov020_AiUsesFinalDestiny(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_AiCompareBoards(effect->player) < 0;
}
