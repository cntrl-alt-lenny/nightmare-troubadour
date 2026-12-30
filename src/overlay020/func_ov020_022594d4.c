typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

typedef struct {
    int unk0;
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

typedef struct OamManager OamManager;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Struct_02096fa8 data_02096fa8;
extern OamManager gOv020_BoardOamManager;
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

        if (hand->player == (gOv020_DuelInfo.unk4 ^ 1)) {
            x = data_ov020_0227d794[1] - 9;
            s.attr &= 0xc1fffcff;
        } else {
            x = data_ov020_0227d794[0] - 7;
            s.attr = (s.attr & 0xc1fffcff) | 0x10000000;
        }
        if (data_02096fa8.unk4_3) {
            x -= 48;
        }
        position(&s, x, data_ov020_0227d784[hand->player == (gOv020_DuelInfo.unk4 ^ 1)] - 16);
        s.tile = (s.tile & 0xfffffc00) | (((hand->arrowHold == -1) * 512 + 1024) / 128);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &s, 1);
    }
    if (has_next(hand)) {
        int x;

        if (hand->player == (gOv020_DuelInfo.unk4 ^ 1)) {
            x = data_ov020_0227d794[0] - 7;
            s.attr = (s.attr & 0xc1fffcff) | 0x10000000;
        } else {
            x = data_ov020_0227d794[1] - 9;
            s.attr &= 0xc1fffcff;
        }
        if (data_02096fa8.unk4_3) {
            x -= 48;
        }
        position(&s, x, data_ov020_0227d784[hand->player == (gOv020_DuelInfo.unk4 ^ 1)] - 16);
        s.tile = (s.tile & 0xfffffc00) | (((hand->arrowHold == 1) * 512 + 1024) / 128);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &s, 1);
    }
    hand->arrowHold = 0;
}
