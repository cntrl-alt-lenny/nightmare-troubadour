#include "../game/ov020_board.h"

extern Ov020BoardCard *Ov020_ScrollToHandCardEntry(Ov020HandView *hand, int index);

Ov020BoardCard *Ov020_FetchBoardCardEntry(Ov020BoardEntries *board, int player, int area, int index) {
    u32 slot;

    switch (area) {
    case 12:
    case 13:
    case 14:
    case 15:
        return &board->piles[player][area - 12].top;
    case 11:
        return Ov020_ScrollToHandCardEntry(&board->hands[player], index);
    }
    slot = area + index;
    if (slot <= 10) {
        return &board->field[player][slot];
    }
    if ((u32)area <= 4) {
        return &board->extra[player][area];
    } else {
        return 0;
    }
}
