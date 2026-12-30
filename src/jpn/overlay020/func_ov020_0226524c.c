#include "../game/ov020_markers.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_shared.h"
#include "game/types.h"

extern int func_ov020_02229d60(int player, int area, u32 index);

void func_ov020_0226524c(Ov020BoardMarkers *board, int setCursor) {
    int pass;
    int side;
    int i;
    int count;
    int index;

    if (data_ov020_02280e28.active == 0) {
        return;
    }
    for (pass = 0; pass < 2; pass++) {
        side = gOv020_DuelInfo.localPlayer ^ pass;
        board->selectable[side] = 0;
        for (i = 0; i <= 10; i++) {
            if (func_ov020_02229d60(side, i, 0) & 0x800) {
                board->selectable[side] |= 1 << i;
                if (setCursor) {
                    Ov020_SetBoardCursor(board, side, i, 0);
                }
                setCursor = 0;
            }
        }
        count = board->entries.hands[side].count;
        if (count >= 8) {
            count = 8;
        }
        for (i = count - 1; i >= 0; i--) {
            index = i + board->entries.hands[side].first;
            if (func_ov020_02229d60(side, 11, index) & 0x800) {
                board->selectable[side] |= 1 << (i + 16);
                if (setCursor) {
                    Ov020_SetBoardCursor(board, side, 11, index);
                }
                setCursor = 0;
            }
        }
    }
}
