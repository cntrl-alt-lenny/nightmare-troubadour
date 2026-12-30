#include "../game/ov020_board.h"

int Ov020_IsPileAnimating(Ov020PileView *pile) {
    if (Ov020_GetCardAnimationBusyValue(&pile->top) != 0) {
        return 1;
    }
    return Ov020_GetCardAnimationBusyValue(&pile->second) != 0;
}
