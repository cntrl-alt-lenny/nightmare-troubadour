#include "game/ov020_ai.h"
#include "game/ov020_prediction.h"

int Ov020_AiUsesFinalDestiny(Ov020Effect *effect) {
    return Ov020_AiCompareBoards(effect->player) < 0;
}
