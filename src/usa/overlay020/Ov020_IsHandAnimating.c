#include "../game/ov020_board.h"

int Ov020_IsHandAnimating(Ov020HandView *hand) {
    int i;
    Ov020BoardCard *card = hand->cards;

    for (i = 0; i < HAND_WINDOW; i++, card++) {
        if (Ov020_GetCardAnimationBusyValue(card)) {
            return 1;
        }
    }
    return hand->shuffleTicks != 0;
}
