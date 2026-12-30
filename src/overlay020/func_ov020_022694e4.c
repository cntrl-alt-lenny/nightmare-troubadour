typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef struct Ov020BoardCard {
    s8 active;
    s8 extraRotation;
    s8 angle;
    s8 flip;
    short moveTicks;
    short x, y;
    Ov020BoardLocation location;
    int cardId;
    int flashTicks;
} Ov020BoardCard;

typedef struct Ov020HandView {
    Ov020BoardCard cards[8];
    int player;
    int count;
    int first;
    int arrowHold;
    int previousHold;
    int shuffleTicks;
    int highlightedArrow;
    u32 revealed[4];
} Ov020HandView;

typedef struct Ov020PileView {
    Ov020BoardCard top, second;
    Ov020BoardLocation location;
    short count;
} Ov020PileView;

typedef struct Ov020BoardEntries {
    Ov020BoardCard field[2][11];
    Ov020BoardCard extra[2][5];
    Ov020PileView piles[2][4];
    Ov020HandView hands[2];
} Ov020BoardEntries;

struct Ov020BoardMarkers;
typedef struct SoundEntry SoundEntry;

extern Ov020BoardCard *Ov020_FetchBoardCardEntry(Ov020BoardEntries *board, int player, int area, int index);
extern int Card_IsToken(int id);
extern void func_ov020_0225a440(Ov020PileView *pile, Ov020BoardCard *src, int onTop);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);
extern void func_ov020_02259f0c(Ov020HandView *hand, Ov020BoardCard *src);
extern void Ov020_RemoveCardFromPileView(Ov020PileView *pile);
extern void func_ov020_02259e78(Ov020HandView *hand, int index);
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

void func_ov020_022694e4(Ov020BoardEntries *board, int cardId, Ov020BoardLocation *src,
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
            func_ov020_0225a440(&board->piles[dst->player][dst->area - 12], card, !belowTop);
            Sound_PlayEffect(0x33, -1, 0, 1);
        }
        break;
    case 11:
        if (Card_IsToken(cardId) == 0) {
            func_ov020_02259f0c(&board->hands[dst->player], card);
            Sound_PlayEffect(0x33, -1, 0, 1);
        }
        break;
    default: {
        int slot = dst->area + dst->index;
        moveCursor = 1;
        if (slot <= 10) {
            CopyBoardCard(&board->field[dst->player][slot], card);
            Sound_PlayEffect(0x33, -1, 0, 1);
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
        func_ov020_02259e78(&board->hands[src->player], src->index);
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
