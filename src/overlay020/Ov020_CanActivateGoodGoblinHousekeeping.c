#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020PlayerCount data_ov020_0228105c[];
extern int Ov020_CountInGraveByExactId(int side, u32 id);

int Ov020_CanActivateGoodGoblinHousekeeping(Ov020Effect *effect) {
    u32 inGrave = Ov020_CountInGraveByExactId(effect->player, effect->id);

    return data_ov020_0228105c[effect->player & 1].count >= inGrave + 1;
}
