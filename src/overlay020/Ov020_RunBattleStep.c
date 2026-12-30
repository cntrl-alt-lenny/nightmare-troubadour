#include "game/ov020_tables.h"
#include "game/ov020_duel.h"
#include "game/ov020_battle.h"

int Ov020_RunBattleStep(int player)
{
    Ov020PlayerStep fn = gOv020_BattleSteps[gOv020_Duel.battleStep];
    if (fn != 0) {
        if (fn(player)) {
            gOv020_Duel.battleStepState = 0;
            gOv020_Duel.battleStep = gOv020_Duel.battleStep + 1;
        }
        return 0;
    }
    return 1;
}
