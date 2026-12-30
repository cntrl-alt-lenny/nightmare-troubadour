#include "game/ov020_duel_info.h"
#include "game/ov020_oam.h"
#include "game/save.h"

typedef struct {
    u8 pad0[0x14];
} Ov020BoardCard;

typedef struct {
    Ov020BoardCard cards[8];
    int player;
    int count;
    int first;
    u8 padAC[0xc];
    int arrowHold;
} Ov020HandView;

typedef struct {
    u32 attr;
    u16 tile;
} Sprite;

extern int data_ov020_0227d784[2];
extern int data_ov020_0227d794[2];

extern void func_ov020_02258cc0(Ov020BoardCard *card);
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);

static inline void position(Sprite *s, int x, int y) {
    s->attr = (s->attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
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

void func_ov020_022594d4(Ov020HandView *hand) {
    int i;
    Ov020BoardCard *card = hand->cards;
    Sprite s;

    for (i = 0; i < 8; i++, card++) {
        func_ov020_02258cc0(card);
    }
    s.attr = 0x8000a000;
    s.tile = 0x1800;
    if (has_prev(hand)) {
        int x;

        if (hand->player == (gOv020_DuelInfo.localPlayer ^ 1)) {
            x = data_ov020_0227d794[1] - 9;
            s.attr &= 0xc1fffcff;
        } else {
            x = data_ov020_0227d794[0] - 7;
            s.attr = (s.attr & 0xc1fffcff) | 0x10000000;
        }
        if (gSave.unk4_3) {
            x -= 48;
        }
        position(&s, x, data_ov020_0227d784[hand->player == (gOv020_DuelInfo.localPlayer ^ 1)] - 16);
        s.tile = (s.tile & 0xfffffc00) | (((hand->arrowHold == -1) * 512 + 1024) / 128);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &s, 1);
    }
    if (has_next(hand)) {
        int x;

        if (hand->player == (gOv020_DuelInfo.localPlayer ^ 1)) {
            x = data_ov020_0227d794[0] - 7;
            s.attr = (s.attr & 0xc1fffcff) | 0x10000000;
        } else {
            x = data_ov020_0227d794[1] - 9;
            s.attr &= 0xc1fffcff;
        }
        if (gSave.unk4_3) {
            x -= 48;
        }
        position(&s, x, data_ov020_0227d784[hand->player == (gOv020_DuelInfo.localPlayer ^ 1)] - 16);
        s.tile = (s.tile & 0xfffffc00) | (((hand->arrowHold == 1) * 512 + 1024) / 128);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &s, 1);
    }
    hand->arrowHold = 0;
}
