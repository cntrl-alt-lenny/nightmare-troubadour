#include "game/ov020_areas.h"
#include "../game/ov020_board.h"
#include "../game/ov020_card_search.h"
#include "../game/ov020_slot_stats.h"

void Ov020_RefreshPileView(Ov020PileView *pile) {
    Ov020BoardLocation location;

    pile->count = Ov020_GetPileCount(pile->location.player, pile->location.area);
    if (pile->count != 0) {
        pile->location.index = (unsigned short)(pile->location.area == DECK ? 0 : pile->count - 1);
        pile->location.faceUp = (unsigned short)Ov020_IsCardVisible(pile->location.player,
                pile->location.area, pile->location.index);
        pile->location.battlePosition = 0;
        Ov020_InitBoardCard(&pile->top, Ov020_GetRawCardIdAt(pile->location.player,
                pile->location.area, pile->location.index), &pile->location);
        if (pile->count <= 1) {
            return;
        }
        location = pile->location;
        location.index = (unsigned short)(location.area == DECK ? 1 : pile->count - 2);
        location.faceUp = (unsigned short)Ov020_IsCardVisible(location.player, location.area,
                location.index);
        location.battlePosition = 0;
        Ov020_InitBoardCard(&pile->second, Ov020_GetRawCardIdAt(location.player, location.area,
                location.index), &location);
    } else {
        pile->location.index = 0;
        pile->top.active = 0;
    }
}
