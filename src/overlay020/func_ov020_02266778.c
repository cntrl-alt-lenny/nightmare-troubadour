typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 from, to, current;
} OamArea;

typedef struct {
    int index;
    OamArea sprites, matrices;
    u16 id, pad12;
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
    Ov020BoardCard field[2][11];
    Ov020BoardCard extra[2][5];
    char pad280[0x2f8];
} Ov020BoardEntries;

typedef struct {
    Ov020BoardEntries entries;
    char pad578[0x18];
    Ov020BoardLocation unk590;
    char pad592[0x3e];
    int unk5D0;
    int unk5D4;
    int unk5D8;
    int unk5DC;
    int unk5E0;
    int unk5E4;
} Ov020BoardView;

typedef struct {
    int unk0;
    int localPlayer;
} Ov020DuelInfo;

extern Ov020DuelInfo gOv020_DuelInfo;
extern const short gSinCosTable[];
extern OamManager gOv020_BoardOamManager;
extern void func_ov020_02268c9c(Ov020Point *out, void *board, int player, int area, int index);
extern int func_ov020_022675c8(Ov020BoardView *board);
extern unsigned int Touch_IsHeld(void);
extern void Touch_GetPoint(int *x, int *y);
extern u16 FX_Atan2Idx(int x, int y);
extern void MTX_Rot22_(int *matrix, int a, int b);
extern int NNS_G2dEntryOamManagerAffine(OamManager *s, int *values);
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern Ov020BoardCard *Ov020_FetchBoardCardEntry(Ov020BoardEntries *board, int player, int area, int index);
extern int Ov020_GetCardAnimationBusyValue(Ov020BoardCard *card);
extern int func_ov020_021c2248(int player, int slot, int mode);

void func_ov020_02266778(Ov020BoardView *board) {
    int slot;
    int angle;
    int x;
    int y;
    int affine;
    Sprite arrow;
    Ov020Point start, end, pos;
    Ov020Point p1, p2, p3, p4, p5;
    int matrix[4];

    if (board->unk5D0 == 0) {
        return;
    }
    arrow.attr = 0x80002000;
    arrow.tile = 0x14d0;
    if (board->unk5D0 >= 3) {
        func_ov020_02268c9c(&p1, board, board->unk5D8, board->unk5DC, 0);
        start = p1;
        if (board->unk5D0 == 3) {
            if (func_ov020_022675c8(board) != 0 && Touch_IsHeld() != 0) {
                Touch_GetPoint(&end.x, &end.y);
            } else {
                func_ov020_02268c9c(&p2, board, board->unk590.player, board->unk590.area,
                        board->unk590.index);
                end = p2;
            }
        } else if (board->unk5E4 > 4) {
            func_ov020_02268c9c(&p3, board, board->unk5E0, 7, 0);
            end = p3;
        } else {
            func_ov020_02268c9c(&p4, board, board->unk5E0, board->unk5E4, 0);
            end = p4;
        }
        angle = -FX_Atan2Idx(start.x - end.x, start.y - end.y) & 0xffff;
        if (board->unk5D4 < 0x80) {
            if (board->unk5D8 == (gOv020_DuelInfo.localPlayer ^ 1)) {
                angle = (angle - 0x8000) * board->unk5D4 / 0x80 + 0x8000;
            } else {
                angle = (short)angle * board->unk5D4 / 0x80;
            }
            angle &= 0xffff;
            x = start.x;
            y = start.y;
        } else {
            x = start.x + (board->unk5D4 - 0x80) * (end.x - start.x) / 0x80;
            y = start.y + (board->unk5D4 - 0x80) * (end.y - start.y) / 0x80;
        }
        MTX_Rot22_(matrix, gSinCosTable[(angle >> 4) * 2], gSinCosTable[(angle >> 4) * 2 + 1]);
        x -= angle > 0 && angle <= 0x8000 ? 1 : 0;
        y -= angle > 0x4000 && angle <= 0xc000 ? 1 : 0;
        arrow.attr = (arrow.attr & 0xfe00ff00) | ((y - 16) & 0xff) | (((x - 16) & 0x1ff) << 16);
        affine = NNS_G2dEntryOamManagerAffine(&gOv020_BoardOamManager, matrix);
        arrow.attr = (arrow.attr & 0xc1fffcff) | 0x100 | (affine << 25);
        arrow.tile = (arrow.tile & ~0x3ff) | 0xd8;
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &arrow, 1);
        if (board->unk5D4 > 0x80) {
            arrow.attr = (arrow.attr & 0xfe00ff00) | ((start.y - 16) & 0xff) |
                    (((start.x - 16) & 0x1ff) << 16);
            arrow.tile = (arrow.tile & ~0x3ff) | 0xe0;
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &arrow, 1);
        }
    }
    for (slot = 0; slot < 5; slot++) {
        if (board->unk5D0 > 2 && slot == board->unk5DC) {
            continue;
        }
        if (Ov020_GetRawCardIdAt(board->unk5D8, slot, 0) == 0) {
            continue;
        }
        if (Ov020_GetCardAnimationBusyValue(
                    Ov020_FetchBoardCardEntry(&board->entries, board->unk5D8, slot, 0)) != 0) {
            continue;
        }
        if (func_ov020_021c2248(board->unk5D8, slot, 1) == 0) {
            continue;
        }
        func_ov020_02268c9c(&p5, board, board->unk5D8, slot, 0);
        pos = p5;
        arrow.attr = (arrow.attr & 0xfe00ff00) | ((pos.y - 16) & 0xff) |
                (((pos.x - 16) & 0x1ff) << 16);
        arrow.attr = (arrow.attr & 0xc1fffcff) |
                (board->unk5D8 == (gOv020_DuelInfo.localPlayer ^ 1) ? 0x30000000 : 0);
        arrow.tile = (arrow.tile & ~0x3ff) | 0xd0;
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &arrow, 1);
    }
}
