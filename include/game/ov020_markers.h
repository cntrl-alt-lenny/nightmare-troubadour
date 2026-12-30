#ifndef GAME_OV020_MARKERS_H_
#define GAME_OV020_MARKERS_H_

#include "game/types.h"
#include "ov020_board.h"

/* The cursor uses bit 14 for visibility. The same bit means face up on a card. */
typedef union {
    Ov020BoardLocation location;  /* Only player, area and index have the same meaning. */
    struct { u16 player:1, area:5, index:8, visible:1, unk15:1; };
} Ov020Cursor;

typedef struct Ov020BoardMarkers {
    Ov020BoardEntries unk00;
    int previewTicks, unk57c, tick, unk584;
    u32 unk588[2];
    Ov020Cursor cursor, unk592, unk594;
    char unk596[0x86];
} Ov020BoardMarkers;

int Ov020_GetBoardCursorAlpha(Ov020BoardMarkers *self);
int Ov020_ShouldTreatCursorAsOpposing(Ov020BoardMarkers *self);
void Ov020_SetBoardCursor(struct Ov020BoardMarkers *board, int player, int area, int index);
void Ov020_ShowBoardCardBriefly(Ov020BoardMarkers *board, int player, int area, int index);

#endif /* GAME_OV020_MARKERS_H_ */
