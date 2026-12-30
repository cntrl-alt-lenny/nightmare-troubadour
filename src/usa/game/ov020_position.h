/* Screen positions passed between the duel board and its drawing routines. */
#ifndef GAME_OV020_POSITION_H_
#define GAME_OV020_POSITION_H_

typedef struct { int x, y; } Ov020Point;

void Ov020_GetPileBasePosition(Ov020Point *out, int player, int area);

struct Ov020BoardEntries;
void func_ov020_02266930(Ov020Point *out, struct Ov020BoardEntries *board,
        int player, int area, int index);

#endif
