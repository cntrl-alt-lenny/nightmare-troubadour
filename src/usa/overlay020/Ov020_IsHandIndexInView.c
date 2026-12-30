#include "../game/ov020_board.h"

int Ov020_IsHandIndexInView(Ov020HandView *hand, int index) {
    int first = hand->first;

    if (index < first) {
        return 0;
    }
    return index < first + HAND_WINDOW;
}
