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

extern OamManager gOv020_BoardOamManager;
extern int func_ov020_021c3a58(int player, int slot);
extern void func_ov020_02268c9c(Ov020Point *out, void *board, int player, int area, int index);
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);

void func_ov020_02266eb0(void *board) {
    Sprite sprite;
    Ov020Point pos;
    Ov020Point out;
    int player;
    int slot;

    sprite.attr = 0x80000000;
    sprite.tile = 0x4d1a;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < 10; slot++) {
            if (func_ov020_021c3a58(player, slot) == 0) {
                func_ov020_02268c9c(&out, board, player, slot, 0);
                pos = out;
                sprite.attr = (sprite.attr & 0xfe00ff00) | ((pos.y - 0x10) & 0xff) |
                        (((pos.x - 0x10) & 0x1ff) << 16);
                NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
            }
        }
    }
}
