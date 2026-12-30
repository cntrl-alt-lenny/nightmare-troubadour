#include "../game/ov020_turn_view.h"

int Ov020_NextDuelRandom15(void) {
    u32 seed = data_ov020_0227f9cc.randomSeed;

    seed = seed * 0x5d588b65 + 0x75bcd15;
    data_ov020_0227f9cc.randomSeed = seed;
    return (seed >> 16) & 0x7fff;
}
