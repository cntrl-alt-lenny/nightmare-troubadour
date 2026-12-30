#include "../game/ov020_dialog.h"
#include <nitro/g2.h>

typedef unsigned short u16;

typedef struct {
    int palette;
    const char *name;
} Ov020ButtonStyle;

typedef struct {
    u16 tiles[32];
} MapRow;

extern const Ov020ButtonStyle data_ov020_0227b438[];

static inline int IsPressed(Ov020DialogButton *button) {
    if (button->active != 0 && button->pressTicks != 0) {
        return 1;
    } else {
        return 0;
    }
}

void func_ov020_022602b0(Ov020DialogButton *button) {
    int picture;
    int tile;
    int y;
    int x;

    if (button->active == 0 || button->label == 14) {
        return;
    }
    if (button->label >= 15) {
        if (IsPressed(button)) {
            picture = !(button->pressTicks & 4);
        } else {
            picture = button->highlight;
        }
        tile = (data_ov020_0227b438[button->label].palette << 12) | (button->tiles / 64 + picture * 16);
        for (y = 0; y < 4; y++) {
            for (x = 0; x < 4; x++) {
                MapRow *rows = (MapRow *)G2S_GetBG2ScrPtr();

                rows[button->y + y].tiles[button->x + x] = tile;
                tile++;
            }
        }
    } else {
        if (IsPressed(button)) {
            picture = !(button->pressTicks & 4);
        } else {
            picture = button->highlight;
        }
        tile = (data_ov020_0227b438[button->label].palette << 12) | (picture * 24 + button->tiles / 64);
        for (y = 0; y < 4; y++) {
            for (x = 0; x < 6; x++) {
                MapRow *rows = (MapRow *)G2S_GetBG3ScrPtr();

                rows[button->y + y].tiles[button->x + x] = tile;
                tile++;
            }
        }
    }
}
