#include "game/ov020_board.h"
#include "game/ov020_areas.h"
#include "game/ov020_position.h"
#include "game/ov020_duel_info.h"

/* The definition takes Ov020PilePoint *out first. Returning the point keeps the stack layout. */
extern Ov020Point Ov020_GetPileBasePosition(int player, int area);

void Ov020_GetPileTopPosition(Ov020Point *out, Ov020PileView *pile) {
    Ov020Point pos = Ov020_GetPileBasePosition(pile->location.player, pile->location.area);
    int height = pile->count / 10;
    int flip;

    if (height > 3) {
        height = 3;
    }
    int extraDeck = pile->location.area == EXTRA_DECK;
    int opposing = pile->location.player == (gOv020_DuelInfo.localPlayer ^ 1);
    flip = extraDeck ^ opposing;
    switch (height) {
    case 1:
        pos.y -= 1;
        break;
    case 2:
        pos.x += flip ? -1 : 1;
        pos.y -= 2;
        break;
    case 3:
        pos.x += flip ? -1 : 1;
        pos.y -= 3;
        break;
    }
    *out = pos;
}
