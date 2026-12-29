#include "game/ov020_board.h"
#include "game/ov020_markers.h"
#include "game/scene2d.h"

struct Ov020BoardMarkers;
struct SoundEntry;

void Ov020_ChangeBoardCardPosition(void *board, Ov020BoardLocation *location) {
    Ov020BoardCard *card = Ov020_FetchBoardCardEntry(board, location->player, location->area,
            location->index);
    if (card != 0) {
        card->location = *location;
        card->moveTicks = CARD_MOVE_TICKS;
        Sound_PlayEffect(0x35, -1, 0, 1);
    }
    Ov020_SetBoardCursor(board, location->player, location->area, location->index);
}
