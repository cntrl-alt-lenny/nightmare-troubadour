#include "game/ov020_ai.h"

int Ov020_AiShouldGainLife(Ov020Effect *effect) {
    return Ov020_AiRateLifeGain(effect->player);
}
