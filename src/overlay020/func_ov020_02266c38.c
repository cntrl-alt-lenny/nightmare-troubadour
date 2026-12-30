typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    unsigned short from, to, current;
} OamArea;

typedef struct {
    int index;
    OamArea sprites, matrices;
    unsigned short id, pad12;
    int copyWholeRange;
} OamManager;

typedef struct {
    u32 attr;
    u16 tile;
} Sprite;

typedef struct {
    int x;
    int y;
} Ov020Point;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
} Ov020Location;

typedef struct {
    char pad0[0x5a8];
    Ov020Location unk5a8[16];
    int unk5c8;
    int unk5cc;
} Ov020Board;

extern OamManager gOv020_BoardOamManager;
extern void func_ov020_02268c9c(Ov020Point *out, void *board, int player, int area, int index);
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);

static inline void getPoint(Ov020Point *result, Ov020Board *board, int player, int area, int index) {
    Ov020Point point;

    func_ov020_02268c9c(&point, board, player, area, index);
    *result = point;
}

static inline int placeSprite(int x, int y, int shape) {
    return (y & 0xff) | shape | ((x & 0x1ff) << 16);
}

/* The rotation parameter only counts for the two affine effects. */
static inline void setSprite(Sprite *sprite, const Ov020Point *center, int radius, int priority,
        int effect, int shape, int tile, int palette, u32 rotation) {
    int y = center->y - radius;

    if (effect == 0x100 || effect == 0x300) {
        sprite->attr = (rotation << 25) | placeSprite(center->x - radius, y, shape) | effect;
    } else {
        sprite->attr = placeSprite(center->x - radius, y, shape) | effect;
    }
    sprite->tile = tile | (priority << 10) | (palette << 12);
}

void func_ov020_02266c38(Ov020Board *board) {
    int i = board->unk5c8 - 1 - (board->unk5cc > 0 ? 1 : 0);

    if (board->unk5cc != 0) {
        Ov020Point start;
        Sprite animation;
        int frame;
        int flip;

        if (board->unk5cc > 0) {
            frame = (16 - board->unk5cc) / 4;
            flip = 0;
        } else {
            frame = (-1 - board->unk5cc) / 4;
            flip = 0x10000000;
        }
        getPoint(&start, board, board->unk5a8[i + 1].player, board->unk5a8[i + 1].area,
                board->unk5a8[i + 1].index);
        setSprite(&animation, &start, 16, 1, flip, 0x80002000,
                (frame * 0x400 + 0x8f00) / 128, 1, 0);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &animation, 1);
    }
    for (; i >= 0; i--) {
        Ov020Point position;
        Sprite sprite;

        getPoint(&position, board, board->unk5a8[i].player, board->unk5a8[i].area,
                board->unk5a8[i].index);
        setSprite(&sprite, &position, 8, 1, 0, 0x40002000,
                ((i + 1 >= 9 ? 9 : i + 1) * 0x100 + 0x7800) / 128, 1, 0);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        setSprite(&sprite, &position, 16, 1, 0, 0x80002000, 0xe8, 1, 0);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
    }
}
