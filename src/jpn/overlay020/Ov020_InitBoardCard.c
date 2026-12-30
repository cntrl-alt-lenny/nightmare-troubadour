#include "../game/ov020_view.h"
#include "../game/ov020_position.h"
#include "../game/ov020_board.h"
#include "../game/ov020_duel_info.h"

void Ov020_InitBoardCard(Ov020BoardCard *card, int cardId, Ov020BoardLocation *location) {
    Ov020Point point;
    Ov020Point out;

    card->active = 1;
    card->cardId = cardId;
    card->location = *location;
    card->moveTicks = 0;
    card->flip = card->location.faceUp << 3;
    card->angle = (((card->location.player == (gOv020_DuelInfo.localPlayer ^ 1)) * 2 -
            card->location.battlePosition) & 3) << 3;
    out = func_ov020_0226669c(&data_ov020_02280840.entries, card->location.player, card->location.area,
            card->location.index);
    point = out;
    card->x = point.x;
    card->y = point.y;
    card->flashTicks = 0;
}
