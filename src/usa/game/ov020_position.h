/* Screen positions passed between the duel board and its drawing routines. */
#ifndef GAME_OV020_POSITION_H_
#define GAME_OV020_POSITION_H_

typedef struct { int x, y; } Ov020Point;

struct Ov020BoardEntries;
struct Ov020HandView;
struct Ov020PileView;

Ov020Point Ov020_GetPileBasePosition(int player, int area);
Ov020Point Ov020_GetPileTopPosition(struct Ov020PileView *pile);
Ov020Point func_ov020_02257b74(struct Ov020HandView *hand, int index);
Ov020Point func_ov020_02266930(struct Ov020BoardEntries *board, int player, int area, int index);

#endif
