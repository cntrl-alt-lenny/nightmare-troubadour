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
    char unk596[0xa];
    int unk5A0, unk5A4;
    char pad5A8[0xc];
    int markCount, unk5b8, unk5bc, markFade;
    union {
        Ov020BoardLocation links[16];
        struct { int unk5C4, unk5C8, unk5CC; };
    };
    int linkCount, linkTimer;   /* positive on addition, negative on resolution */
    char unk5ec[0x30];
} Ov020BoardMarkers;

int Ov020_GetBoardCursorAlpha(Ov020BoardMarkers *self);
int Ov020_ShouldTreatCursorAsOpposing(Ov020BoardMarkers *self);
void Ov020_SetBoardCursor(struct Ov020BoardMarkers *board, int player, int area, int index);
void Ov020_ShowBoardCardBriefly(Ov020BoardMarkers *board, int player, int area, int index);

int func_ov020_0226525c(Ov020BoardMarkers *unused);

#endif /* GAME_OV020_MARKERS_H_ */
