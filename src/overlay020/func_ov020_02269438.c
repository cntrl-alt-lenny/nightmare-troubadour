typedef signed char s8;
typedef unsigned short u16;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef struct {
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

typedef struct Ov020BoardEntries Ov020BoardEntries;

extern Ov020BoardCard *Ov020_FetchBoardCardEntry(Ov020BoardEntries *board, int player, int area, int index);
extern void func_ov020_022694e4(Ov020BoardEntries *board, int cardId, Ov020BoardLocation *src,
                                Ov020BoardLocation *dst);

void func_ov020_02269438(Ov020BoardEntries *board, int cardId, Ov020BoardLocation *src, Ov020BoardLocation *dst) {
    Ov020BoardCard *card = Ov020_FetchBoardCardEntry(board, src->player, src->area, src->index);

    if (card != 0 && card->active != 0) {
        func_ov020_022694e4(board, cardId, src, dst);
        card = Ov020_FetchBoardCardEntry(board, dst->player, dst->area, dst->index);
        if (card != 0) {
            card->moveTicks = 0;
        }
    }
}
