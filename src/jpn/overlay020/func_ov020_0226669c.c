#include "../game/ov020_board.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_position.h"
#include "../game/save.h"

extern int data_ov020_0227b39c[2];
extern int data_ov020_0227b38c[2];
extern Ov020Point data_ov020_0227b394;

Ov020Point func_ov020_0226669c(Ov020BoardEntries *board, int player, int area, int index) {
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
        return func_ov020_022578ec(&board->hands[player], index);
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
    return point;
}
