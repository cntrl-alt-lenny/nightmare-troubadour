#include "game/ov020_board.h"
#include "game/ov020_field.h"
#include "game/ov020_slot_stats.h"

void Ov020_InitPileView(Ov020PileView *pile, int player, int area) {
    Ov020BoardLocation location;
    int faceUp;

    pile->count = 0;
    faceUp = Ov020_IsCardVisible(player, area, 0);
    location.player = (unsigned short)player;
    location.area = (unsigned short)area;
    location.index = 0;
    location.faceUp = (unsigned short)faceUp;
    location.battlePosition = 0;
    pile->location = location;
    pile->top.active = 0;
}
