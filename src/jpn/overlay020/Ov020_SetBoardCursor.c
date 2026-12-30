#include "../game/ov020_markers.h"
#include "../game/ov020_duel_info.h"

static inline u16 PackLocation(u16 player, u16 area, u16 index, int faceUp) {
    Ov020BoardWord word;

    word.location.player = player;
    word.location.area = area;
    word.location.index = index;
    word.location.faceUp = faceUp;
    word.location.battlePosition = 0;
    return word.raw;
}

void Ov020_SetBoardCursor(struct Ov020BoardMarkers *board, int player, int area, int index) {
    if ((unsigned)area >= 16) {
        int count;

        player = gOv020_DuelInfo.localPlayer;
        count = board->entries.hands[player].count;
        if (count >= 8) {
            count = 8;
        }
        index = board->entries.hands[player].first + count / 2;
        board->cursor.raw = PackLocation(player, 11, index, 0);
    } else if (area <= 4 && (unsigned)index >= 16) {
        board->cursor.raw = PackLocation(player, area, 0, 0);
    } else {
        board->cursor.raw = PackLocation(player, area, index, 1);
    }
    board->requested.raw = PackLocation(player, area, index, 0);
}
