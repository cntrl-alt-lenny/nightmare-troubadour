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
