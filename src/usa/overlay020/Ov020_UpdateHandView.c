#include "../game/ov020_board.h"

void Ov020_UpdateHandView(Ov020HandView *hand) {
    int i;
    Ov020BoardCard *entry;

    entry = hand->cards;
    for (i = 0; i < HAND_WINDOW; i++) {
        Ov020_UpdateBoardCard(entry);
        entry++;
    }
    entry = hand->cards;
    for (i = 0; i < HAND_WINDOW; i++) {
        int index = hand->first + i;
        if (index < hand->count) {
            Ov020BoardLocation location = entry->location;
            if (location.faceUp) {
                hand->revealed[index / 32] |= 1u << (index & 0x1f);
            }
        }
        entry++;
    }
    if (hand->previousHold == hand->arrowHold) {
        hand->arrowHold = 0;
    }
    hand->previousHold = hand->arrowHold;
    if (hand->shuffleTicks != 0) {
        hand->shuffleTicks = hand->shuffleTicks - 1;
        if (hand->shuffleTicks == HAND_SHUFFLE_TICKS / 2) {
            Ov020_RefreshHandView(hand, hand->first, 1);
        }
    }
}
