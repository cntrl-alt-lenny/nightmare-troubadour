#include "../game/ov020_turn_view.h"
#include "../game/ov020_attack.h"
#include "../game/ov020_field_counts.h"

#include "../game/ov020_effect.h"

int Ov020_CanActivateDiffusionWaveMotion(Ov020Effect *self, Ov020Effect *unusedContext) {
    int result;

    result = Ov020_CountMonsters(1 - self->player);
    if (result == 0)
        return 0;
    if (data_ov020_0227fc6c.phase != 2)
        return 0;
    result = Ov020_CanStillEnterBattlePhase(self->player);
    return (result != 0) ? 1 : 0;
}
