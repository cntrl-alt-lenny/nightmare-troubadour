#ifndef GAME_OV020_MARKERS_H_
#define GAME_OV020_MARKERS_H_

#include "game/types.h"
#include "ov020_board.h"

/* The cursor uses bit 14 for visibility. The same bit means face up on a card. */
typedef union {
    u16 raw;
    Ov020BoardLocation location;  /* Only player, area and index have the same meaning. */
    struct { u16 player:1, area:5, index:8, visible:1, unk15:1; };
} Ov020Cursor;

typedef struct Ov020BoardMarkers {
    Ov020BoardEntries entries;
    int previewTicks, missedTouch, tick, opponentWait;
    u32 selectable[2];          /* low half for areas, high half for visible hand cards */
    Ov020Cursor cursor, requested, previous;
    Ov020BoardWord marks[5];   /* 0x596 */
    int markCount, markFade;
    Ov020BoardLocation links[16]; /* 0x5a8 */
    int linkCount, linkTimer;   /* positive on addition, negative on resolution */
    char unk5d0[0x68];
} Ov020BoardMarkers;

int Ov020_GetBoardCursorAlpha(Ov020BoardMarkers *self);
int Ov020_ShouldTreatCursorAsOpposing(Ov020BoardMarkers *self);
void Ov020_SetBoardCursor(struct Ov020BoardMarkers *board, int player, int area, int index);
void Ov020_ShowBoardCardBriefly(Ov020BoardMarkers *board, int player, int area, int index);

int func_ov020_022675c8(Ov020BoardMarkers *unused);

void func_ov020_02267cf0(Ov020BoardMarkers *self, int player, int area, int index, int fusion);

#endif /* GAME_OV020_MARKERS_H_ */
