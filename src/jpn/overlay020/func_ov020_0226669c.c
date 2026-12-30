#include "../game/ov020_board.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_position.h"
#include "../game/save.h"

extern int data_ov020_0227b39c[2];
extern int data_ov020_0227b38c[2];
extern Ov020Point data_ov020_0227b394;

extern void Ov020_GetPileTopPosition(Ov020Point *out, Ov020PileView *pile);
extern void func_ov020_022578ec(Ov020Point *out, Ov020HandView *hand, int index);

/* The base position uses an output pointer. Returning a point adds a copy in the area 10 call. */
void func_ov020_0226669c(Ov020Point *out, Ov020BoardEntries *board, int player, int area, int index) {
    Ov020Point point;
    int other = gOv020_DuelInfo.localPlayer ^ 1;
    int isOpponent = player == other;
    int twiceOpponent = isOpponent * 2;
    int direction = 1 - twiceOpponent;
    int slot;

    switch (area) {
    case 10:
        Ov020_GetPileBasePosition(out, player, area);
        return;
    case 12:
    case 13:
    case 14:
    case 15:
        Ov020_GetPileTopPosition(out, &board->piles[player][area - 12]);
        return;
    case 11:
        func_ov020_022578ec(out, &board->hands[player], index);
        return;
    }
    slot = area + index;
    if (slot < 10) {
        int side = player == other;
        point.x = data_ov020_0227b39c[side] + (slot % 5) * (direction * 25);
        point.y = data_ov020_0227b38c[side] + (slot / 5) * (direction * 27);
    } else if (area <= 4) {
        int side = player == other;
        point.x = data_ov020_0227b39c[side] + (area % 5) * (direction * 25);
        point.y = data_ov020_0227b38c[side];
    } else {
        point = data_ov020_0227b394;
    }
    if (gSave.unk4_3) {
        point.x -= 48;
    }
    *out = point;
}
