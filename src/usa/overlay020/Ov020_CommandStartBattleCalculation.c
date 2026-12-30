#include "../game/ov020_command.h"
#include "../game/ov020_duel.h"
#include "../game/ov020_turn_view.h"

void Ov020_CommandStartBattleCalculation(void) {
    data_ov020_0227fc6c.battleStep = 6;
    data_ov020_0227fc6c.battleStepState = (gOv020_CommandQueue.current.a & 1) == 0;
    gOv020_Duel.flags |= 1;
    gOv020_CommandQueue.active = 0;
}
