#include "game/ov020_ai.h"

int Ov020_AiUsesJowgenTheSpiritualist(Ov020Effect *effect) {
    return Ov020_CountFittingSlotsOf(effect, effect->player) == 0;
}
