#include "../game/ov020_markers.h"
#include "../game/ov020_view.h"

enum { PREVIEW_TICKS = 96 };

void Ov020_ShowBoardCardBriefly(Ov020BoardMarkers *board, int player, int area, int index) {
    Ov020Cursor location;

    location.player = player;
    location.area = area;
    location.index = index;
    location.visible = 1;
    location.unk15 = 0;
    board->cursor = location;
    board->previewTicks = PREVIEW_TICKS;
    Ov020_SetCardTextView(1);
}
