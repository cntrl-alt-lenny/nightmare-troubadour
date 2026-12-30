typedef unsigned short u16;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef struct Ov020BoardCard Ov020BoardCard;
typedef struct Ov020BoardEntries Ov020BoardEntries;
struct Ov020BoardMarkers;

extern Ov020BoardCard *Ov020_FetchBoardCardEntry(
        Ov020BoardEntries *board, int player, int area, int index);
extern void Ov020_InitBoardCard(Ov020BoardCard *card, int cardId, Ov020BoardLocation *location);
extern void Ov020_SetBoardCursor(struct Ov020BoardMarkers *board, int player, int area, int index);

void func_ov020_022698f4(void *board, int cardId, Ov020BoardLocation *location) {
    Ov020BoardCard *card = Ov020_FetchBoardCardEntry(
            board, location->player, location->area, location->index);

    if (card != 0) {
        Ov020_InitBoardCard(card, cardId, location);
    }
    Ov020_SetBoardCursor(board, location->player, location->area, location->index);
}
