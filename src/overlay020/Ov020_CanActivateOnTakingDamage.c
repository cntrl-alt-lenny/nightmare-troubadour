#include "game/ov020_effect_steps.h"
#include "game/ov020_battle.h"

int Ov020_CanActivateOnTakingDamage(Ov020Effect *effect) {
    switch (effect->event) {
    case EVENT_DAMAGE:
        if (((effect->value << 10) >> 31) == effect->player) {
            return 1;
        }
        break;
    case 16:
        if (((effect->value << 15) >> 31) == effect->player) {
            return 1;
        }
        break;
    }
    return 0;
}
