#include "../game/ov020_board.h"

struct Ov020BoardMarkers;

extern void Ov020_SetBoardCursor(struct Ov020BoardMarkers *board, int player, int area, int index);

void func_ov020_02267588(void *board, int cardId, Ov020BoardLocation *location) {
    Ov020BoardCard *card = Ov020_FetchBoardCardEntry(
            board, location->player, location->area, location->index);

    if (card != 0) {
        Ov020_InitBoardCard(card, cardId, location);
    }
    Ov020_SetBoardCursor(board, location->player, location->area, location->index);
}
