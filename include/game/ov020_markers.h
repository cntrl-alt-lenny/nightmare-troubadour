#ifndef GAME_OV020_MARKERS_H_
#define GAME_OV020_MARKERS_H_

#include "ov020_board.h"
#include "ov020_field.h"

/* The cursor uses bit 14 for visibility. The same bit means face up on a card. */
typedef union {
    u16 raw;
    Ov020BoardLocation location;  /* Only player, area and index have the same meaning. */
    struct { u16 player:1, area:5, index:8, visible:1, unk15:1; };
} Ov020Cursor;

enum { HAND_MASK_SHIFT = 16, MARK_FADE_TICKS = 32, LINK_TICKS = 16 };

typedef struct Ov020BoardMarkers {
    Ov020BoardEntries entries;
    int previewTicks, missedTouch, tick, opponentWait;
    u32 selectable[2];          /* low half for areas, high half for visible hand cards */
    Ov020Cursor cursor, requested, previous;
    u16 pad596;
    int pressedAgain, unk59C;
    u16 copies[10];             /* 0x5a0, tributes only. Fusion uses the card list. */
    int markCount, shownCount, materialNumber, markFade;
    Ov020BoardLocation links[16];
    int linkCount, linkTimer;   /* positive on addition, negative on resolution */
    u16 relations[2][11];
    int unusable;
} Ov020BoardMarkers;

int Ov020_GetBoardCursorAlpha(Ov020BoardMarkers *self);
int Ov020_ShouldTreatCursorAsOpposing(Ov020BoardMarkers *self);
void Ov020_SetBoardCursor(struct Ov020BoardMarkers *board, int player, int area, int index);
void Ov020_ShowBoardCardBriefly(Ov020BoardMarkers *board, int player, int area, int index);

#endif /* GAME_OV020_MARKERS_H_ */
