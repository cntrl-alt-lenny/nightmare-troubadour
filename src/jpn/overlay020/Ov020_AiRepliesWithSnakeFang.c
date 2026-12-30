#include "../game/ov020_ai.h"
#include "../game/ov020_ai_event.h"

int Ov020_AiRepliesWithSnakeFang(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (Ov020_CountFittingSlotsOf(effect, 1 - effect->player) == 0) {
        return 0;
    }
    return Ov020_AiIsFirstTargetOrBroadThreat(effect, previous);
}
