#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020PlayerCount data_ov020_02281068[];
extern Ov020PlayerCount data_ov020_02281060[];
extern Ov020PlayerCount data_ov020_0228105c[];

int Ov020_CanActivateChaosGreed(Ov020Effect *effect) {
    int result = 0;
    int ready = 0;
    int player = effect->player & 1;

    if (data_ov020_02281068[player].count >= 4 && data_ov020_02281060[player].count == 0) {
        ready = 1;
    }
    if (ready && data_ov020_0228105c[player].count >= 2) {
        result = 1;
    }
    return result;
}
