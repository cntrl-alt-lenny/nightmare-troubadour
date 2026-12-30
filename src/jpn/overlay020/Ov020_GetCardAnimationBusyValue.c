#include "../game/ov020_board.h"

int Ov020_GetCardAnimationBusyValue(Ov020BoardCard *card) {
    if (!card->active) {
        return 0;
    }
    return card->flashTicks ? 1 : card->moveTicks;
}
