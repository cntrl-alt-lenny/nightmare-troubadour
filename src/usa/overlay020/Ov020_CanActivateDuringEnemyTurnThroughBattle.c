#include "../game/ov020_effect.h"
#include "../game/ov020_turn_view.h"

int Ov020_CanActivateDuringEnemyTurnThroughBattle(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (data_ov020_0227fc6c.turnPlayer != 1 - effect->player) {
        return 0;
    }
    return (unsigned int)data_ov020_0227fc6c.phase <= 3;
}
