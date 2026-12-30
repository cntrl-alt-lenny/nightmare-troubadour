#include "../game/ov020_board.h"

void Ov020_UpdatePileView(Ov020PileView *pile) {
    Ov020_UpdateBoardCard(&pile->top);
    Ov020_UpdateBoardCard(&pile->second);
}
