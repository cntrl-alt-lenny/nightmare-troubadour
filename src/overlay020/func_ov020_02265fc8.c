typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef struct {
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

typedef struct {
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

typedef struct {
    Ov020BoardCard top, second;
    Ov020BoardLocation location;
    short count;
} Ov020PileView;

typedef struct {
    Ov020BoardCard field[2][11];
    Ov020BoardCard extra[2][5];
    Ov020PileView piles[2][4];
    Ov020HandView hands[2];
} Ov020BoardEntries;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    u8 pad0[0x2c];
    u32 frame;
} SharedState;

extern Ov020DuelInfo gOv020_DuelInfo;
extern SharedState gSharedState;
extern void func_ov020_022594d4(Ov020HandView *hand);
extern void func_ov020_0225a8d8(Ov020PileView *pile);
extern void func_ov020_02258cc0(Ov020BoardCard *card);

void func_ov020_02265fc8(Ov020BoardEntries *entries) {
    int i, j;
    int k;
    Ov020PileView *pile;

    for (i = 0; i < 2; i++) {
        func_ov020_022594d4(&entries->hands[i]);
    }
    for (k = 0; k < 2; k++) {
        j = 0;
        pile = entries->piles[gOv020_DuelInfo.localPlayer ^ k];
        for (; j < 4; j++, pile++) {
            func_ov020_0225a8d8(pile);
        }
    }
    for (i = 0; i < 2; i++) {
        if (gSharedState.frame & 8) {
            for (j = 0; j < 5; j++) {
                func_ov020_02258cc0(&entries->extra[i][j]);
            }
        }
        for (j = 0; j <= 10; j++) {
            func_ov020_02258cc0(&entries->field[i][j]);
        }
    }
}
