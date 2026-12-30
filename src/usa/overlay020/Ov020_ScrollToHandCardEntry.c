#include "../game/ov020_board.h"

Ov020BoardCard *Ov020_ScrollToHandCardEntry(Ov020HandView *hand, int index) {
    Ov020_ScrollHandToCard(hand, index);
    return &hand->cards[index - hand->first];
}
