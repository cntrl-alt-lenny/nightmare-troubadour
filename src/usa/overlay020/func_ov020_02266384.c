#include "../game/ov020_position.h"
#include "../game/ov020_board.h"
#include "game/ov020_areas.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_markers.h"
#include "../game/save.h"

extern Ov020Point data_ov020_0227b628;
extern int data_ov020_0227b630[2];
extern int data_ov020_0227b620[2];

extern int func_ov020_0225785c(Ov020HandView *hand, int x, int y);
extern void func_ov020_022654e0(Ov020BoardMarkers *board, int setCursor);

int func_ov020_02266384(Ov020BoardMarkers *self, int x, int y) {
    int i, handIndex;
    Ov020HandView *hand;
    int side, dx, dy;

    for (i = 0, hand = self->entries.hands; i < 2; i++, hand++) {
        handIndex = func_ov020_0225785c(hand, x, y);
        if (handIndex >= 0) {
            Ov020Cursor cursor;

            if (Ov020_ScrollHandToCard(&self->entries.hands[i], handIndex)) {
                func_ov020_022654e0(self, 0);
            }
            cursor.player = i;
            cursor.area = HAND;
            cursor.index = handIndex;
            cursor.visible = 1;
            cursor.unk15 = 0;
            self->cursor.raw = cursor.raw;
            return 1;
        }
    }
    side = gOv020_DuelInfo.localPlayer;
    if (gSave.unk4_3) {
        x += 48;
    }
    if (y < data_ov020_0227b628.y) {
        side ^= 1;
        x = data_ov020_0227b628.x * 2 - x;
        y = data_ov020_0227b628.y * 2 - y;
    }
    dx = x - (data_ov020_0227b630[0] - 12);
    if (dx >= -25) {
        if (dx < 0) {
            Ov020Cursor cursor;

            dy = y - (data_ov020_0227b620[0] - 13);
            if (dy >= 0 && dy < 54) {
                cursor.player = side;
                cursor.area = dy < 27 ? FIELD_SLOT : EXTRA_DECK;
                cursor.index = 0;
                cursor.visible = 1;
                cursor.unk15 = 0;
                self->cursor.raw = cursor.raw;
                return 1;
            }
        } else if (dx < 125) {
            int column = dx / 25;
            Ov020Cursor cursor;

            dy = y - (data_ov020_0227b620[0] - 13);
            if (dx % 25 == 0 || dy % 27 == 0) {
                return 0;
            }
            if (dy >= 0 && dy < 54) {
                cursor.player = side;
                cursor.area = column + (dy < 27 ? 0 : 5);
                cursor.index = 0;
                cursor.visible = 1;
                cursor.unk15 = 0;
                self->cursor.raw = cursor.raw;
                return 1;
            }
            return 0;
        } else if (dx < 150) {
            Ov020Cursor cursor;

            dy = y - (data_ov020_0227b620[0] - 13);
            if (dx % 25 == 0 || dy % 27 == 0) {
                return 0;
            }
            if (dy >= 0 && dy < 54) {
                cursor.player = side;
                cursor.area = dy < 27 ? GRAVE : DECK;
                cursor.index = 0;
                cursor.visible = 1;
                cursor.unk15 = 0;
                self->cursor.raw = cursor.raw;
                return 1;
            }
        } else if (dx < 175) {
            Ov020Cursor cursor;

            dy = y - (data_ov020_0227b620[0] - 13);
            if (dx % 25 == 0 || dy % 27 == 0) {
                return 0;
            }
            if (dy >= 0 && dy < 27) {
                cursor.player = side;
                cursor.area = REMOVED;
                cursor.index = 0;
                cursor.visible = 1;
                cursor.unk15 = 0;
                self->cursor.raw = cursor.raw;
                return 1;
            }
        }
    }
    return 0;
}
