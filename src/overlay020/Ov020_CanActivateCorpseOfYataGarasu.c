#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020PlayerCount data_ov020_0228105c[];

int Ov020_CanActivateCorpseOfYataGarasu(Ov020Effect *effect) {
    return data_ov020_0228105c[effect->player & 1].count != 0 ? 2 : 0;
}
