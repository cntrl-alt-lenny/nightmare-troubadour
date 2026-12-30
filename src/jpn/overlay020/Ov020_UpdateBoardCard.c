#include "../game/ov020_view.h"
#include "../game/ov020_position.h"
#include "../game/ov020_board.h"
#include "../game/ov020_duel_info.h"

extern void func_ov020_0226669c(Ov020Point *out, Ov020BoardEntries *board, int player, int area, int index);

void Ov020_UpdateBoardCard(Ov020BoardCard *card) {
    Ov020Point destination, position, out, out0;

    if (card->active == 0) {
        return;
    }
    if (card->moveTicks == 8) {
        if (((((((card->location.player == (gOv020_DuelInfo.localPlayer ^ 1)) * 2 -
                card->location.battlePosition) & 3) << 3) - card->angle) & 31) == 16) {
            card->extraRotation = 1;
        }
        card->moveTicks--;
        return;
    }
    if (card->moveTicks != 0) {
        int angle;

        if (card->flip != (card->location.faceUp << 3)) {
            card->flip = (card->flip + 1) & 15;
        }
        angle = (((card->location.player == (gOv020_DuelInfo.localPlayer ^ 1)) * 2 -
                card->location.battlePosition) & 3) << 3;
        if (card->angle != angle) {
            if (((angle - card->angle) & 31) <= 16) {
                card->angle = (card->angle + 1 + card->extraRotation) & 31;
            } else {
                card->angle = (card->angle - 1 - card->extraRotation) & 31;
            }
        }
        func_ov020_0226669c(&out, &data_ov020_02280840.entries, card->location.player,
                card->location.area, card->location.index);
        destination = out;
        card->x = destination.x + card->moveTicks * (card->x - destination.x) / (card->moveTicks + 1);
        card->y = destination.y + card->moveTicks * (card->y - destination.y) / (card->moveTicks + 1);
        card->moveTicks--;
    } else {
        card->flip = card->location.faceUp << 3;
        card->angle = (((card->location.player == (gOv020_DuelInfo.localPlayer ^ 1)) * 2 -
                card->location.battlePosition) & 3) << 3;
        func_ov020_0226669c(&out0, &data_ov020_02280840.entries, card->location.player,
                card->location.area, card->location.index);
        position = out0;
        card->x = position.x;
        card->y = position.y;
        if (card->flashTicks != 0) {
            card->flashTicks--;
        }
    }
}
