#include "../game/ov020_board.h"

void Ov020_InitHandView(Ov020HandView *hand, int player) {
    hand->player = player;
    hand->count = 0;
    hand->first = 0;
    hand->arrowHold = 0;
    hand->previousHold = 0;
    hand->shuffleTicks = 0;
    hand->highlightedArrow = 0;
}
