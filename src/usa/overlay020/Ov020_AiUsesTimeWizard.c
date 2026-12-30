#include "../game/ov020_ai.h"
#include "../game/ov020_prediction.h"

int Ov020_AiUsesTimeWizard(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_AiCompareBoards(effect->player) <= 0;
}
