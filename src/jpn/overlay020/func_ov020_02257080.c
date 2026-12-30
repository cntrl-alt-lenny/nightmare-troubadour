#include "../game/ov020_board.h"
#include "../game/sprite_cell.h"
#include "nnsys/g2d.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_oam.h"
#include "../game/save.h"

extern int data_ov020_0227b160[2];
extern int data_ov020_0227b170[2];

extern void func_ov020_0225686c(Ov020BoardCard *card);

static inline void position(Sprite *s, int x, int y) {
    s->attr01 = (s->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline u32 has_prev(Ov020HandView *hand) {
    int result;

    if (hand->first > 0) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

static inline u32 has_next(Ov020HandView *hand) {
    int result;

    if (hand->first < hand->count - 8) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

void func_ov020_02257080(Ov020HandView *hand) {
    int i;
    Ov020BoardCard *card = hand->cards;
    Sprite s;

    for (i = 0; i < 8; i++, card++) {
        func_ov020_0225686c(card);
    }
    s.attr01 = 0x8000a000;
    s.attr2 = 0x1800;
    if (has_prev(hand)) {
        int x;

        if (hand->player == (gOv020_DuelInfo.localPlayer ^ 1)) {
            x = data_ov020_0227b170[1] - 9;
            s.attr01 &= 0xc1fffcff;
        } else {
            x = data_ov020_0227b170[0] - 7;
            s.attr01 = (s.attr01 & 0xc1fffcff) | 0x10000000;
        }
        if (gSave.unk4_3) {
            x -= 48;
        }
        position(&s, x, data_ov020_0227b160[hand->player == (gOv020_DuelInfo.localPlayer ^ 1)] - 16);
        s.attr2 = (s.attr2 & 0xfffffc00) | (((hand->highlightedArrow == -1) * 512 + 1024) / 128);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &s, 1);
    }
    if (has_next(hand)) {
        int x;

        if (hand->player == (gOv020_DuelInfo.localPlayer ^ 1)) {
            x = data_ov020_0227b170[0] - 7;
            s.attr01 = (s.attr01 & 0xc1fffcff) | 0x10000000;
        } else {
            x = data_ov020_0227b170[1] - 9;
            s.attr01 &= 0xc1fffcff;
        }
        if (gSave.unk4_3) {
            x -= 48;
        }
        position(&s, x, data_ov020_0227b160[hand->player == (gOv020_DuelInfo.localPlayer ^ 1)] - 16);
        s.attr2 = (s.attr2 & 0xfffffc00) | (((hand->highlightedArrow == 1) * 512 + 1024) / 128);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &s, 1);
    }
    hand->highlightedArrow = 0;
}
