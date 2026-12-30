typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef union {
    Ov020BoardLocation bits;
    u16 raw;
} Ov020LocationWord;

typedef struct Ov020BoardCard {
    s8 active;
    s8 extraRotation;
    s8 angle;
    s8 flip;
    short moveTicks;
    short x, y;
    Ov020BoardLocation location;
    int cardId;
    int flashTicks;
} Ov020BoardCard;

typedef struct Ov020HandView {
    Ov020BoardCard cards[8];
    int player;
    int count;
    int first;
    int arrowHold;
    int previousHold;
    int shuffleTicks;
    int highlightedArrow;
    u32 revealed[4];
} Ov020HandView;

typedef struct Ov020PileView {
    Ov020BoardCard top, second;
    Ov020BoardLocation location;
    short count;
} Ov020PileView;

typedef struct Ov020BoardEntries {
    Ov020BoardCard field[2][11];
    Ov020BoardCard extra[2][5];
    Ov020PileView piles[2][4];
    Ov020HandView hands[2];
} Ov020BoardEntries;

typedef struct Ov020BoardView {
    Ov020BoardEntries entries;
    int unk578;
    int unk57C;
    int unk580;
    int unk584;
    u32 selectable[2];
    Ov020LocationWord unk590;
    Ov020LocationWord unk592;
    Ov020LocationWord unk594;
    char pad596[0xe];
    int unk5A4;
    char pad5A8[0x24];
    int unk5CC;
    int unk5D0;
    int unk5D4;
} Ov020BoardView;

typedef struct {
    int randomSeed;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    u16 active;
    u16 unk2_0 : 1;
    u16 area : 5;
    u16 unk2_6 : 10;
    char pad4[0x28];
    int actions[5];
    int unk40[5];
    int unk54[5];
    int unk68;
    int unk6c;
    int unk70;
} Ov020ActionMenu;

typedef struct {
    char pad0[0xa4];
    int unkA4;
    int unkA8;
    int unkAC;
} Unk_02282ac8;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
} Dialog;

typedef struct {
    char pad0[0x42];
    u16 unk42;
} Unk02094c60;

typedef struct {
    char pad0[0x9d4];
    int unk9d4;
} Unk_0228204c;

typedef struct Ov020CardText Ov020CardText;
typedef struct SoundEntry SoundEntry;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Ov020ActionMenu data_ov020_022834ac;
extern Unk_02282ac8 data_ov020_02282ac8;
extern Dialog data_ov020_02282c80;
extern Ov020CardText data_ov020_022835c4;
extern Unk02094c60 data_02094c60;
extern Unk_0228204c data_ov020_0228204c;

extern int func_ov020_021c9c0c(int player);
extern void func_ov020_0226a980(Ov020ActionMenu *menu, int active);
extern void func_ov020_02267704(void *unused);
extern void Ov020_SetCardTextView(int showText);
extern int func_ov020_0225ecec(Dialog *dialog);
extern u32 Touch_IsHeld(void);
extern int func_ov020_022675c8(Ov020BoardView *board);
extern void Touch_GetPoint(int *x, int *y);
extern int func_ov020_022686f0(Ov020BoardView *board, int x, int y);
extern u32 Touch_IsPressed(void);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);
extern int func_02006498(void);
extern void func_ov020_0226a898(Ov020ActionMenu *menu, int index);
extern u32 func_02006590(void);
extern int func_ov020_02267774(Ov020BoardView *self);
extern void func_ov020_0226a8dc(Ov020ActionMenu *menu);
extern void func_ov020_02267e84(Ov020BoardView *self);
extern void Ov020_UpdateHandView(Ov020HandView *hand);
extern void Ov020_UpdateBoardCard(Ov020BoardCard *card);
extern void Ov020_UpdatePileView(Ov020PileView *pile);
extern void func_ov020_0226ebcc(Ov020CardText *self, int card);
extern Ov020BoardCard *Ov020_FetchBoardCardEntry(Ov020BoardEntries *board, int player, int area, int index);

static inline int IsActive(void) {
    return data_ov020_02282ac8.unkAC > 0;
}

void func_ov020_02266fe4(Ov020BoardView *board) {
    int player, index;
    int x, y, releaseX, releaseY;
    Ov020LocationWord previous;
    Ov020BoardLocation location;
    int changed, hit;
    Ov020BoardCard *card;
    u32 keys;

    board->unk57C = 0;
    if (func_ov020_021c9c0c(gOv020_DuelInfo.localPlayer ^ 1)) {
        board->unk584++;
        if (board->unk584 == 30) {
            func_ov020_0226a980(&data_ov020_022834ac, 1);
            func_ov020_02267704(board);
        }
    } else {
        if (board->unk584 != 0 && !func_ov020_021c9c0c(gOv020_DuelInfo.localPlayer) &&
                data_ov020_022834ac.active != 0) {
            if (data_ov020_02282ac8.unkA4 != 0) {
                Ov020_SetCardTextView(0);
            }
            func_ov020_0226a980(&data_ov020_022834ac, 0);
        }
        board->unk584 = 0;
    }
    switch (IsActive()) {
    case 0:
        if ((func_ov020_021c9c0c(gOv020_DuelInfo.localPlayer) || board->unk584 >= 15) &&
                !func_ov020_0225ecec(&data_ov020_02282c80)) {
            if (Touch_IsHeld()) {
                if (func_ov020_022675c8(board) || data_ov020_02282c80.unk0 != 0) {
                    changed = data_ov020_02282ac8.unkA8 != 0;
                    data_ov020_02282ac8.unkA8 = 0;
                    Touch_GetPoint(&x, &y);
                    previous.raw = board->unk590.raw;
                    hit = func_ov020_022686f0(board, x, y);
                    if (changed || previous.bits.player != board->unk590.bits.player ||
                            previous.bits.area != board->unk590.bits.area ||
                            previous.bits.index != board->unk590.bits.index) {
                        if (Touch_IsPressed()) {
                            Sound_PlayEffect(0x38, -1, 0, 3);
                        }
                    }
                    if (!hit) {
                        board->unk57C = 1;
                    }
                    if (Touch_IsPressed()) {
                        if (hit) {
                            if (board->unk594.raw == board->unk590.raw && func_02006498()) {
                                switch (data_ov020_022834ac.unk40[1]) {
                                case 0:
                                case 1:
                                    func_ov020_0226a898(&data_ov020_022834ac, 1);
                                    break;
                                }
                            }
                            board->unk594.raw = board->unk590.raw;
                        } else {
                            board->unk594.bits.area = 31;
                        }
                    }
                }
            } else if (func_02006590()) {
                if (func_ov020_022675c8(board)) {
                    Touch_GetPoint(&releaseX, &releaseY);
                    if (func_ov020_022686f0(board, releaseX, releaseY) &&
                            data_ov020_022834ac.active != 0 && func_ov020_02267774(board) &&
                            board->unk594.raw == board->unk590.raw) {
                        func_ov020_0226a8dc(&data_ov020_022834ac);
                    }
                }
            } else if (data_ov020_02282ac8.unkA8 == 0) {
                func_ov020_02267e84(board);
            }
        }
    }
    for (player = 0; player < 2; player++) {
        Ov020_UpdateHandView(&board->entries.hands[player]);
    }
    for (player = 0; player < 2; player++) {
        for (index = 0; index < 5; index++) {
            Ov020_UpdateBoardCard(&board->entries.extra[player][index]);
        }
        for (index = 0; index <= 10; index++) {
            Ov020_UpdateBoardCard(&board->entries.field[player][index]);
        }
    }
    for (player = 0; player < 2; player++) {
        for (index = 0; index < 4; index++) {
            Ov020_UpdatePileView(&board->entries.piles[player][index]);
        }
    }
    if (board->unk578 != 0) {
        board->unk578--;
        if (board->unk578 == 0 && data_ov020_02282ac8.unkA4 != 0) {
            Ov020_SetCardTextView(0);
        }
    }
    board->unk580++;
    if (board->unk5A4 != 0) {
        board->unk5A4--;
    }
    if (board->unk5CC > 0) {
        board->unk5CC--;
    }
    if (board->unk5CC < 0) {
        board->unk5CC++;
    }
    if (board->unk5D0 == 3 && board->unk5D4 < 0x80) {
        board->unk5D4 += 0x10;
    }
    if (board->unk5D0 == 4 && board->unk5D4 < 0x100) {
        board->unk5D4 += 0x10;
    }
    if (data_ov020_02282ac8.unkA8 == 2 && data_ov020_02282c80.unkC != 0) {
        func_ov020_0226ebcc(&data_ov020_022835c4, data_ov020_02282c80.unkC);
    } else {
        card = Ov020_FetchBoardCardEntry(&board->entries, board->unk590.bits.player,
                board->unk590.bits.area, board->unk590.bits.index);
        if (card != 0 && card->active != 0) {
            location = card->location;
            if (location.faceUp || (location.player == gOv020_DuelInfo.localPlayer &&
                    location.area != 13)) {
                func_ov020_0226ebcc(&data_ov020_022835c4, card->cardId);
            } else {
                func_ov020_0226ebcc(&data_ov020_022835c4, 0);
            }
        } else {
            func_ov020_0226ebcc(&data_ov020_022835c4, -1);
        }
    }
    keys = data_02094c60.unk42;
    if ((keys & 0x200) && !(keys & 0x100)) {
        data_ov020_0228204c.unk9d4 = 1;
        return;
    }
    if ((keys & 2) || ((keys & 0x100) && !(keys & 0x200))) {
        data_ov020_0228204c.unk9d4 = -1;
        return;
    }
    data_ov020_0228204c.unk9d4 = 0;
}
