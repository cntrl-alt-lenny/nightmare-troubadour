typedef unsigned short u16;
typedef unsigned int u32;

typedef struct OamManager OamManager;

typedef struct {
    u32 attr;
    u16 tile;
} Sprite;

typedef struct {
    int x;
    int y;
} Ov020Point;

typedef struct {
    char pad0[0x590];
    u16 player : 1;
    u16 area : 5;
} Ov020Board;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    char pad0[0x2c];
    u32 unk2c;
} Struct_02094160;

typedef struct {
    int unk0;
    int unk4;
} Ov020DuelInfo;

extern Struct_02094160 gSharedState;
extern Ov020DuelInfo gOv020_DuelInfo;
extern OamManager gOv020_BoardOamManager;

extern int func_ov020_021bfd34(int player, int slot, int otherPlayer, int otherSlot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_IsCardProhibited(int cardId, int copy);
extern int func_ov020_021bfc48(int player, int slot, int index);
extern int func_ov020_021c7000(int player, int slot, int otherPlayer, int otherSlot);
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

void func_ov020_022660c4(Ov020Board *board) {
    int player;
    int slot;
    int relation;

    if (board->area > 10) {
        return;
    }
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 10; slot++) {
            relation = 0;
            if (gSharedState.unk2c & 8) {
                if (func_ov020_021bfd34(player, slot, board->player, board->area)) {
                    relation = 6;
                }
            }
            if (func_ov020_021ca8b8(player, slot)->unk0 != 0) {
                if (relation == 0 && board->player == player && board->area == slot) {
                    if (Ov020_IsCardProhibited(func_ov020_021ca8b8(player, slot)->unk0,
                            func_ov020_021ca8b8(player, slot)->unk0_13 +
                            func_ov020_021ca8b8(player, slot)->unk0_22 * 2)) {
                        relation = 7;
                    } else if (func_ov020_021ca8b8(player, slot)->unkC != 0) {
                        if ((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1) {
                            relation = 7;
                        }
                    } else if (player == gOv020_DuelInfo.unk4) {
                        if (func_ov020_021bfc48(player, slot, 0)) {
                            relation = 7;
                        }
                    }
                }
                if (relation == 0) {
                    relation = func_ov020_021c7000(player, slot, board->player, board->area);
                }
                if (relation == 0) {
                    relation = func_ov020_021c7000(board->player, board->area, player, slot);
                }
            }
            if (relation != 0) {
                Ov020Point position;
                Sprite sprite;
                int tile;

                getPoint(&position, board, player, slot, 0);
                tile = (relation - 1) * 0x100 + 0x8600;
                sprite.attr = placeSprite(position.x - 8, position.y - 8, 0x40002000);
                sprite.tile = (tile / 128) | 0x1400;
                NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
            }
        }
    }
}
