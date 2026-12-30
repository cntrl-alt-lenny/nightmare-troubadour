#include "../game/ov020_board.h"

extern void func_ov020_02266ee4(Ov020BoardEntries *board, int cardId, Ov020BoardLocation *src,
                                Ov020BoardLocation *dst);

void func_ov020_02266e38(Ov020BoardEntries *board, int cardId, Ov020BoardLocation *src, Ov020BoardLocation *dst) {
    Ov020BoardCard *card = Ov020_FetchBoardCardEntry(board, src->player, src->area, src->index);

    if (card != 0 && card->active != 0) {
        func_ov020_02266ee4(board, cardId, src, dst);
        card = Ov020_FetchBoardCardEntry(board, dst->player, dst->area, dst->index);
        if (card != 0) {
            card->moveTicks = 0;
        }
    }
}
