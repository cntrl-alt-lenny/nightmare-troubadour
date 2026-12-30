typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    void *file;
    char *spriteData;
    int map;
    int tileOffset;
    short paletteOffset;
    u16 spriteCount;
    u16 layer : 4;
    u16 useExtendedPalette : 1;
    u16 unk14_5 : 11;
    u16 unk16;
    u8 pad18[0xc];
} GraphicsLoadRequest;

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
    int unk578;
    u8 pad57C[4];
    int unk580;
    u8 pad584[0xc];
    Ov020BoardLocation cursor;
    u8 pad592[0xe];
    int unk5A0;
    int unk5A4;
    u8 pad5A8[0x20];
    int unk5C8;
    int unk5CC;
} Ov020BoardMarkers;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

extern Ov020DuelInfo gOv020_DuelInfo;
extern const char data_ov020_0227ef58[];
extern const char data_ov020_0227ef70[];
extern const char data_ov020_0227ef88[];
extern const char data_ov020_0227efa4[];
extern const char data_ov020_0227efc0[];
extern const char data_ov020_0227efdc[];

extern void *func_02006d98(const char *path, int mode);
extern int func_0201bafc(GraphicsLoadRequest *load);
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);
extern void func_02006d70(void *arg0);
extern void func_ov020_0225ad18(void);
extern void func_ov020_0225a214(void);
extern void Ov020_InitPileView(Ov020PileView *pile, int player, int area);
extern void Ov020_InitHandView(Ov020HandView *hand, int player);

static inline void loadSprites(const char *path, int extendedPalette, int tileOffset, int paletteOffset) {
    GraphicsLoadRequest load;
    void *file = func_02006d98(path, 4);

    func_0201bafc(&load);
    load.file = file;
    load.layer = 9;
    if (extendedPalette) {
        load.useExtendedPalette = 1;
    }
    load.tileOffset = tileOffset;
    load.paletteOffset = paletteOffset;
    GraphicsLoad_Run(&load);
    func_02006d70(file);
}

void func_ov020_02269c58(Ov020BoardMarkers *board) {
    int player, i;

    board->unk578 = 0;
    board->unk580 = 0;
    board->unk5A0 = 0;
    board->unk5A4 = 0;
    board->unk5C8 = 0;
    board->unk5CC = 0;
    board->cursor.player = (u16)gOv020_DuelInfo.unk4;
    board->cursor.area = 11;
    board->cursor.index = 0;
    board->cursor.faceUp = 0;
    loadSprites(data_ov020_0227ef58, 0, 0, 0);
    loadSprites(data_ov020_0227ef70, 1, 0x6800, 0x200);
    loadSprites(data_ov020_0227ef88, 1, 0x7400, -1);
    loadSprites(data_ov020_0227efa4, 1, 0x7800, -1);
    loadSprites(data_ov020_0227efc0, 1, 0x8600, -1);
    loadSprites(data_ov020_0227efdc, 0, 0x8d00, 0x80);
    func_ov020_0225ad18();
    func_ov020_0225a214();
    for (player = 0; player < 2; player++) {
        for (i = 0; i < 4; i++) {
            Ov020_InitPileView(&board->piles[player][i], player, i + 12);
        }
        Ov020_InitHandView(&board->hands[player], player);
    }
}
