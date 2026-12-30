#include "game/ov020_board.h"

typedef unsigned short u16;

void func_ov020_022598dc(Ov020HandView *hand, int reveal) {
    int i;
    Ov020BoardCard *entry = hand->cards;

    for (i = 0; i < 8; i++, entry++) {
        if (i < hand->count) {
            Ov020BoardLocation location = entry->location;
            location.faceUp = (u16)reveal;
            location.battlePosition = 0;
            entry->location = location;
            entry->moveTicks = 8;
        }
    }
}
