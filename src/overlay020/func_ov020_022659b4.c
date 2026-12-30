#include "game/ov020_markers.h"

typedef struct OamManager OamManager;

typedef struct {
    u32 attr01;
    u16 attr2;
} Sprite;

typedef struct {
    int x;
    int y;
} Ov020Point;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocationView;

typedef struct {
    s8 active;
    s8 extraRotation;
    s8 angle;
    s8 flip;
    short moveTicks;
    short x, y;
    Ov020BoardLocationView location;
    int cardId;
    int flashTicks;
} Ov020BoardCardView;

typedef struct {
    Ov020BoardCardView cards[8];
    int player;
    int count;
    int first;
    int arrowHold;
    int previousHold;
    int shuffleTicks;
    int highlightedArrow;
    u32 revealed[4];
} Ov020HandViewView;

typedef struct {
    Ov020BoardCardView top, second;
    Ov020BoardLocationView location;
    short count;
} Ov020PileViewView;

typedef struct {
    Ov020BoardCardView field[2][11];
    Ov020BoardCardView extra[2][5];
    Ov020PileViewView piles[2][4];
    Ov020HandViewView hands[2];
} Ov020BoardEntriesView;

/* The cursor uses bit 14 for visibility. The same bit means face up on a card. */
typedef union {
    u16 raw;
    Ov020BoardLocationView location;
    struct {
        u16 player : 1;
        u16 area : 5;
        u16 index : 8;
        u16 visible : 1;
        u16 unk15 : 1;
    };
} Ov020CursorView;

typedef struct {
    Ov020BoardEntriesView entries;
    int previewTicks;
    int missedTouch;
    int tick;
    int opponentWait;
    u32 selectable[2];
    Ov020CursorView cursor;
    Ov020CursorView requested;
    Ov020CursorView previous;
} Ov020BoardMarkersView;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    u16 active;
} Unk_022834ac;

typedef struct {
    char pad0[0x2c];
    int frame;
} Struct_02094160;

typedef struct {
    char pad0[0xa8];
    int unka8;
} Unk_02282ac8;

extern Unk_022834ac data_ov020_022834ac;
extern Ov020DuelInfo gOv020_DuelInfo;
extern Struct_02094160 gSharedState;
extern const short gSinCosTable[];
extern OamManager gOv020_BoardOamManager;
extern Unk_02282ac8 data_ov020_02282ac8;

extern int func_ov020_0226ac50(unsigned short *active);
extern void func_ov020_02268c9c(Ov020Point *out, Ov020BoardEntriesView *board, int player, int area, int index);
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);
extern u32 Touch_IsHeld(void);
extern int func_ov020_022675c8(Ov020BoardMarkersView *unused);

static inline int is_cursor_visible(const Ov020BoardMarkersView *self) {
    return self->cursor.visible;
}

void func_ov020_022659b4(Ov020BoardMarkersView *self) {
    Sprite sprite;
    Ov020Point deck, zone, card;
    Sprite cursor;
    Ov020Point cursorPosition;
    Ov020Point deckResult, zoneResult, cardResult, cursorResult;
    int colours[6];
    int player, normalPicture, touchedPicture, i, touched, picture, n, alpha;

    if (data_ov020_022834ac.active != 0) {
        sprite.attr01 = 0x80000000;
        sprite.attr2 = 0x351e;
        if (func_ov020_0226ac50(&data_ov020_022834ac.active) != 0) {
            func_ov020_02268c9c(&deckResult, &self->entries, gOv020_DuelInfo.localPlayer, 13, 0);
            deck = deckResult;
            n = gSharedState.frame;
            sprite.attr01 = (sprite.attr01 & 0xfe00ff00) |
                    ((deck.y - 32 + ((gSinCosTable[(((n << 11) & 0xffff) >> 4) * 2] * 4) >> 12)) & 0xff) |
                    (((deck.x - 16) & 0x1ff) << 16);
            sprite.attr01 |= 0x2000;
            sprite.attr01 &= ~0xc00;
            sprite.attr2 = (sprite.attr2 & ~0xf000) | 0x1000;
            sprite.attr2 = (sprite.attr2 & ~0x3ff) | ((((n / 16) & 1) * 0x400 + 0x8f00) / 128);
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        } else {
            normalPicture = ((u32)self->tick >> 1) % 7 * 0x200;
            touchedPicture = (u32)self->tick % 7 * 0x200;
            for (player = 0; player < 2; player++) {
                if (self->previous.player == player && Touch_IsHeld() != 0 &&
                        func_ov020_022675c8(self) != 0) {
                    touched = self->previous.area;
                } else {
                    touched = -1;
                }
                for (i = 0; i <= 10; i++) {
                    if (self->selectable[player] & (1 << i)) {
                        picture = touched == i ? touchedPicture : normalPicture;
                        func_ov020_02268c9c(&zoneResult, &self->entries, player, i, 0);
                        zone = zoneResult;
                        sprite.attr01 = (sprite.attr01 & 0xfe00ff00) |
                                ((zone.y - 16) & 0xff) | (((zone.x - 16) & 0x1ff) << 16);
                        sprite.attr2 = (sprite.attr2 & ~0x3ff) |
                                ((picture + 0x8f00 + (i < 10 ? 1 : 0) * 0xe00) / 128);
                        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
                    }
                }
                if (self->previous.player == player && self->previous.area == 11 &&
                        Touch_IsHeld() != 0 && func_ov020_022675c8(self) != 0) {
                    touched = self->previous.index;
                } else {
                    touched = -1;
                }
                n = self->entries.hands[player].count;
                if (n >= 8) {
                    n = 8;
                }
                for (i = n - 1; i >= 0; i--) {
                    int handIndex = i + self->entries.hands[player].first;

                    if (self->selectable[player] & (1 << (i + 16))) {
                        picture = touched == handIndex ? touchedPicture : normalPicture;
                        func_ov020_02268c9c(&cardResult, &self->entries, player, 11, handIndex);
                        card = cardResult;
                        sprite.attr01 = (sprite.attr01 & 0xfe00ff00) |
                                ((card.y - 16) & 0xff) | (((card.x - 16) & 0x1ff) << 16);
                        sprite.attr2 = (sprite.attr2 & ~0x3ff) | ((picture + 0x8f00) / 128);
                        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
                    }
                }
            }
        }
    }
    if (!is_cursor_visible(self) || (self->previewTicks & 4) || self->missedTouch != 0) {
        return;
    }
    func_ov020_02268c9c(&cursorResult, &self->entries, self->cursor.location.player,
            self->cursor.location.area, self->cursor.location.index);
    cursorPosition = cursorResult;
    cursor.attr01 = (((cursorPosition.x - 16) & 0x1ff) << 16) |
            (((cursorPosition.y - 16) & 0xff) | 0x80000000);
    cursor.attr2 = 0x400;
    if (self->cursor.area <= 9) {
        cursor.attr2 = (cursor.attr2 & ~0x3ff) | 4;
    }
    NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &cursor, 1);
    if (Ov020_ShouldTreatCursorAsOpposing((Ov020BoardMarkers *)self) != 0) {
        colours[0] = 31;
        colours[1] = 24;
        colours[2] = 28;
        colours[3] = 31;
        colours[4] = 3;
        colours[5] = 18;
    } else {
        colours[0] = 0;
        colours[1] = 31;
        colours[2] = 30;
        colours[3] = 0;
        colours[4] = 14;
        colours[5] = 31;
    }
    alpha = 0;
    if (data_ov020_02282ac8.unka8 == 0) {
        alpha = Ov020_GetBoardCursorAlpha((Ov020BoardMarkers *)self);
    }
    n = 256 - alpha;
    for (i = 0; i < 6; i++) {
        colours[i] = 31 + (((colours[i] - 31) * n) >> 8);
    }
    ((u16 *)0x05000600)[15] = colours[0] | (colours[1] << 5) | (colours[2] << 10);
    ((u16 *)0x05000600)[14] = colours[3] | (colours[4] << 5) | (colours[5] << 10);
}
