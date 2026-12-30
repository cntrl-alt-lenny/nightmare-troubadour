#include "../game/ov020_effect_steps.h"
#include "../game/ov020_activation.h"
#include "../game/ov020_battle.h"

int Ov020_CanActivateSpiritReturnOrEffect(Ov020Effect *effect, Ov020Effect *context) {
    if (effect->category == 1 && effect->event == 5) {
        return 2;
    }
    switch (effect->id) {
    case 0x1506:
        return Ov020_DidOpponentTakeBattleDamage(effect, context);
    case TSUKUYOMI:
        return Ov020_CanActivateTurnMonsterFaceDown(effect, context);
    default:
        return 1;
    }
}
