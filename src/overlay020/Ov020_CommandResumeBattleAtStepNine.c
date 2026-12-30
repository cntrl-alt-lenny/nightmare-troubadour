#include "game/ov020_command.h"
#include "game/ov020_turn_view.h"

extern void Ov020_RefreshBattleStats(int apply);

void Ov020_CommandResumeBattleAtStepNine(void) {
    Ov020_RefreshBattleStats(0);
    data_ov020_0228204c.battleStep = 9;
    data_ov020_0228204c.battleStepState = 0;
    gOv020_CommandQueue.active = 0;
}
