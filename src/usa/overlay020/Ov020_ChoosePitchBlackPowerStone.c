#include "../game/ov020_effect.h"
#include "../game/ov020_choose_targets.h"

int Ov020_ChoosePitchBlackPowerStone(Ov020Effect *p, Ov020Effect *x) {
    if (p->targets[2] == 0) return 1;
    return Ov020_ChooseFieldTarget(p, x);
}
