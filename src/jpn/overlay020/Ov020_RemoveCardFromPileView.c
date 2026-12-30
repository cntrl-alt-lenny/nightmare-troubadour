#include "game/ov020_areas.h"
#include "../game/ov020_view.h"
#include "../game/ov020_slot_stats.h"

void Ov020_RemoveCardFromPileView(Ov020PileView *pile) {
    Ov020BoardLocation location;

    pile->count--;
    if (pile->count != 0) {
        pile->location.index = (unsigned short)(pile->location.area == DECK ? 0 : pile->count - 1);
        pile->location.faceUp = (unsigned short)Ov020_IsCardVisible(pile->location.player,
                pile->location.area, pile->location.index);
        pile->location.battlePosition = 0;
        Ov020_InitBoardCard(&pile->top, Ov020_GetRawCardIdAt(pile->location.player,
                pile->location.area, pile->location.index), &pile->location);
        if (pile->count > 1) {
            location = pile->location;
            location.index = (unsigned short)(location.area == DECK ? 1 : pile->count - 2);
            location.faceUp = (unsigned short)Ov020_IsCardVisible(location.player, location.area,
                    location.index);
            location.battlePosition = 0;
            Ov020_InitBoardCard(&pile->second, Ov020_GetRawCardIdAt(location.player, location.area,
                    location.index), &location);
        }
    } else {
        pile->top.active = 0;
    }
}
