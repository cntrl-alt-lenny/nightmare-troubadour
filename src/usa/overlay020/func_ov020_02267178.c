#include "../game/scene2d.h"
#include "../game/ov020_board.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

struct Ov020BoardMarkers;

extern int Card_IsToken(int id);
extern void func_ov020_02258274(Ov020PileView *pile, Ov020BoardCard *src, int onTop);
extern void func_ov020_02257d40(Ov020HandView *hand, Ov020BoardCard *src);
extern void Ov020_RemoveCardFromPileView(Ov020PileView *pile);
extern void func_ov020_02257cac(Ov020HandView *hand, int index);
extern void Ov020_SetBoardCursor(struct Ov020BoardMarkers *board, int player, int area, int index);

static inline void CopyBoardCard(Ov020BoardCard *dst, Ov020BoardCard *src) {
    dst->active = src->active;
    dst->extraRotation = src->extraRotation;
    dst->angle = src->angle;
    dst->flip = src->flip;
    dst->moveTicks = src->moveTicks;
    dst->x = src->x;
    dst->y = src->y;
    dst->location = src->location;
    dst->cardId = src->cardId;
    dst->flashTicks = src->flashTicks;
}

void func_ov020_02267178(Ov020BoardEntries *board, int cardId, Ov020BoardLocation *src,
                         Ov020BoardLocation *dst) {
    int moveCursor;
    Ov020BoardCard *card;

    card = Ov020_FetchBoardCardEntry(board, src->player, src->area, src->index);
    if (card == 0 || card->active == 0) {
        return;
    }
    card->cardId = cardId;
    card->location = *dst;
    card->moveTicks = 8;
    moveCursor = 0;
    switch (dst->area) {
    case 12:
    case 13:
    case 14:
    case 15:
        if (Card_IsToken(cardId) == 0) {
            int belowTop = 0;
            if (dst->area == 13 && dst->index != 0) {
                belowTop = 1;
            }
            func_ov020_02258274(&board->piles[dst->player][dst->area - 12], card, !belowTop);
            func_0202d568(0x33, -1, 0, 1);
        }
        break;
    case 11:
        if (Card_IsToken(cardId) == 0) {
            func_ov020_02257d40(&board->hands[dst->player], card);
            func_0202d568(0x33, -1, 0, 1);
        }
        break;
    default: {
        int slot = dst->area + dst->index;
        moveCursor = 1;
        if (slot <= 10) {
            CopyBoardCard(&board->field[dst->player][slot], card);
            func_0202d568(0x33, -1, 0, 1);
        } else {
            CopyBoardCard(&board->extra[dst->player][dst->area], card);
        }
        break;
    }
    }
    switch (src->area) {
    case 12:
    case 13:
    case 14:
    case 15:
        Ov020_RemoveCardFromPileView(&board->piles[src->player][src->area - 12]);
        break;
    case 11:
        func_ov020_02257cac(&board->hands[src->player], src->index);
        if (moveCursor == 0 && src->index != 0 && src->index >= board->hands[src->player].count) {
            Ov020_SetBoardCursor((struct Ov020BoardMarkers *)board, src->player, 11, src->index - 1);
        }
        break;
    default:
        card->active = 0;
        break;
    }
    if (moveCursor) {
        Ov020_SetBoardCursor((struct Ov020BoardMarkers *)board, dst->player, dst->area, dst->index);
    }
}
