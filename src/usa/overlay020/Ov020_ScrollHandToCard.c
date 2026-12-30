#include "../game/ov020_board.h"

/* Only refresh if the card falls outside the eight visible positions. */

int Ov020_ScrollHandToCard(Ov020HandView *hand, int index) {
    int first = hand->first;

    if (index < first) {
        Ov020_RefreshHandView(hand, index, 0);
        return 1;
    }
    if (index < first + HAND_WINDOW) {
        return 0;
    }
    Ov020_RefreshHandView(hand, index - (HAND_WINDOW - 1), 0);
    return 1;
}
