#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020DuelView data_ov020_0228204c;

int Ov020_CanActivateDuringEnemyTurnThroughBattle(Ov020Effect *effect) {
    if (data_ov020_0228204c.turnPlayer != 1 - effect->player) {
        return 0;
    }
    return (u32)data_ov020_0228204c.phase <= 3;
}
