#include "../game/ov020_duel.h"

unsigned int Ov020_Random(unsigned int upperBound) {
    return (upperBound * Ov020_NextDuelRandom15()) >> 15;
}
