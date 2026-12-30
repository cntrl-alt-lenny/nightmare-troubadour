#include "../game/ov020_turn_view.h"
#include "../game/ov020_field.h"
#include "../game/ov020_effect_steps.h"
#include "../game/ov020_resolve.h"
#include "../game/ov020_summon.h"

int Ov020_ResolveSwitchFittingPositions(Ov020Effect *effect, Ov020Effect *unusedPrevious) {
    int side;

    for (int j, i = 0; i < 2; i++) {
        side = data_ov020_0227f9cc.turnPlayer ^ i;
        for (j = 0; j < 5; j++) {
            if (Ov020_EffectStillFitsSlot(effect, side, j)) {
                Ov020_TryChangePosition(effect, side, j, 0, 0);
            }
        }
    }
    return 0;
}
