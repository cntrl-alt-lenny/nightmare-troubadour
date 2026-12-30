#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

extern int Ov020_CanActivateOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedContext);

int Ov020_CanActivateGearGolemTheMovingFortress(Ov020Effect *effect, Ov020Effect *context) {
    if (data_ov020_0227f9cc.phase != 2) {
        return 0;
    }
    return Ov020_CanActivateOncePerTurn(effect, context);
}
