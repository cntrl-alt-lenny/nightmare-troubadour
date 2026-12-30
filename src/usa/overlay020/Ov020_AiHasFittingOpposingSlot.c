#include "../game/ov020_ai.h"
#include "../game/ov020_ai_event.h"

int Ov020_AiHasFittingOpposingSlot(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    return Ov020_CountFittingSlotsOf(effect, 1 - effect->player) > 0;
}
