#include "../game/ov020_effect_steps.h"
#include "../game/ov020_choose_targets.h"

int Ov020_ChooseSpiritFieldTarget(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->category == 1 && effect->event == 5) {
        return 1;
    }
    switch (effect->id) {
    case 0x1503:
    case TSUKUYOMI:
        return Ov020_ChooseFieldTarget(effect, previous);
    default:
        return 1;
    }
}
