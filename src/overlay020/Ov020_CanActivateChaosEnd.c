#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020PlayerCount data_ov020_02281068[];

int Ov020_CanActivateChaosEnd(Ov020Effect *effect) {
    return data_ov020_02281068[effect->player & 1].count >= 7;
}
