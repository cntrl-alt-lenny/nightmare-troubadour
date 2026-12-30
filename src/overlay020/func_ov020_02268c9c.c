#include "game/ov020_board.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_position.h"
#include "game/save.h"

extern int data_ov020_0227d9c0[2];
extern int data_ov020_0227d9b0[2];
extern Ov020Point data_ov020_0227d9b8;

Ov020Point func_ov020_02268c9c(Ov020BoardEntries *board, int player, int area, int index) {
    Ov020Point point;
    int other = gOv020_DuelInfo.localPlayer ^ 1;
    int isOpponent = player == other;
    int twiceOpponent = isOpponent * 2;
    int direction = 1 - twiceOpponent;
    int slot;

    switch (area) {
    case 10:
        return Ov020_GetPileBasePosition(player, area);
    case 12:
    case 13:
    case 14:
    case 15:
        return Ov020_GetPileTopPosition(&board->piles[player][area - 12]);
    case 11:
        return func_ov020_02259d40(&board->hands[player], index);
    }
    slot = area + index;
    if (slot < 10) {
        int side = player == other;
        point.x = data_ov020_0227d9c0[side] + (slot % 5) * (direction * 25);
        point.y = data_ov020_0227d9b0[side] + (slot / 5) * (direction * 27);
    } else if (area <= 4) {
        int side = player == other;
        point.x = data_ov020_0227d9c0[side] + (area % 5) * (direction * 25);
        point.y = data_ov020_0227d9b0[side];
    } else {
        point = data_ov020_0227d9b8;
    }
    if (gSave.unk4_3) {
        point.x -= 48;
    }
    return point;
}
