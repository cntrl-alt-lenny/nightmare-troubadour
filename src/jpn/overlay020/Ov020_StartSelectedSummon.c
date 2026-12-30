#include "../game/ov020_turn.h"
#include "../game/ov020_summon.h"

int Ov020_StartSelectedSummon(int normalOrSet, int special, int options) {
    func_ov020_0223dd84(TURN.selectedPlayer, TURN.selectedCopy,
            special ? CHOOSE_SPECIAL_SUMMON : normalOrSet, options);
    TURN.selectionDone = 0;
    return 1;
}
