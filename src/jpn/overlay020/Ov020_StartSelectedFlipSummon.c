#include "../game/ov020_turn.h"
#include "../game/ov020_summon.h"

void Ov020_StartSelectedFlipSummon(void) {
    func_ov020_0223ee64(TURN.selectedPlayer, TURN.selectedArea + TURN.selectedIndex);
    TURN.selectionDone = 0;
}
