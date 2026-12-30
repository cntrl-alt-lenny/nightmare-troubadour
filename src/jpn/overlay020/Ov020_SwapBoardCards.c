#include "../game/ov020_board_copy.h"

static inline int flagD(Ov020BoardLocation *v) {
    return v->faceUp;
}

static inline int flagE(Ov020BoardLocation *v) {
    return v->battlePosition;
}

void Ov020_SwapBoardCards(Ov020BoardEntries *board, Ov020BoardLocation *src,
        Ov020BoardLocation *dst) {
    Ov020BoardCard *first, *second;
    /* A typed card temporary changes the five-word copy into a different sequence. */
    int temporary[5];

    first = Ov020_FetchBoardCardEntry(board, src->player, src->area, src->index);
    second = Ov020_FetchBoardCardEntry(board, dst->player, dst->area, dst->index);
    CopyBoardCard((Ov020BoardCard *)temporary, first);
    CopyBoardCard(first, second);
    CopyBoardCard(second, (Ov020BoardCard *)temporary);
    {
        Ov020BoardLocation flags = first->location;
        Ov020BoardLocation newFlags = *src;
        newFlags.faceUp = (u16)flagD(&flags);
        newFlags.battlePosition = (u16)flagE(&flags);
        first->location = newFlags;
        first->moveTicks = CARD_MOVE_TICKS;
    }
    {
        Ov020BoardLocation newFlags;
        Ov020BoardLocation flags = second->location;
        newFlags = *dst;
        newFlags.faceUp = (u16)flagD(&flags);
        newFlags.battlePosition = (u16)flagE(&flags);
        second->location = newFlags;
        second->moveTicks = CARD_MOVE_TICKS;
    }
}
