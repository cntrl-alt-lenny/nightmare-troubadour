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
} Ov020Location;

typedef struct {
    char pad0[0xcc];
} Ov020HandView;

typedef struct {
    char pad0[0x3e0];
    Ov020HandView hands[2];
    char pad578[8];
    int unk580;
    char pad584[0x12];
    Ov020Location unk596[5];
    int unk5A0;
    int unk5A4;
} Ov020Board;

extern const short gSinCosTable[];
extern OamManager gOv020_BoardOamManager;
extern int func_ov020_021bdc34(int player, int copy);
extern int Ov020_ScrollHandToCard(Ov020HandView *hand, int index);
extern int Ov020_IsHandIndexInView(Ov020HandView *hand, int index);
extern void func_ov020_02268c9c(Ov020Point *out, void *board, int player, int area, int index);
extern void MTX_Rot22_(int *matrix, int a, int b);
extern void MTX_ScaleApply22(int *in, int *out, int m01, int m23);
extern int NNS_G2dEntryOamManagerAffine(OamManager *s, int *values);
extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);

void func_ov020_0226638c(Ov020Board *board) {
    int i;
    Ov020Location fading, location;
    Sprite sprite;
    Ov020Point hpos, pos, hp, p;
    int temp[4], scaled[4], matrix[4];
    int n, angle, scale;

    if (board->unk5A0 == 0 && board->unk5A4 == 0) {
        return;
    }
    sprite.attr = 0x80002100;
    sprite.tile = 0x1504;
    if (board->unk5A4 != 0) {
        fading = board->unk596[board->unk5A0];
        if (fading.area == 11) {
            fading.index = (u16)func_ov020_021bdc34(fading.player, fading.index);
            Ov020_ScrollHandToCard(&board->hands[fading.player], fading.index);
        }
        func_ov020_02268c9c(&hp, board, fading.player, fading.area, fading.index);
        hpos = hp;
        n = board->unk5A4;
        scale = n < 16 ? n : 16;
        angle = ((-(board->unk580 + (32 - n)) & 0xff) << 8) >> 4;
        MTX_Rot22_(temp, gSinCosTable[angle * 2], gSinCosTable[angle * 2 + 1]);
        n = (board->unk5A4 << 10) / 32 + 0xc00;
        MTX_ScaleApply22(temp, scaled, n, n);
        sprite.attr = (sprite.attr & 0xfe00ff00) | ((hpos.y - 32) & 0xff) |
                (((hpos.x - 32) & 0x1ff) << 16);
        sprite.tile = (sprite.tile & ~0xf000) | 0x1000;
        sprite.attr = (sprite.attr & ~0xc00) | 0x400;
        n = NNS_G2dEntryOamManagerAffine(&gOv020_BoardOamManager, scaled);
        sprite.attr = (sprite.attr & 0xc1fffcff) | 0x300 | (n << 25);
        G2x_SetBlendAlpha_((volatile unsigned short *)0x04001050, 0, 63, scale, 16 - scale);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
    }
    angle = ((-board->unk580 & 0xff) << 8) >> 4;
    MTX_Rot22_(matrix, gSinCosTable[angle * 2], gSinCosTable[angle * 2 + 1]);
    n = NNS_G2dEntryOamManagerAffine(&gOv020_BoardOamManager, matrix);
    sprite.attr = (sprite.attr & 0xc1fffcff) | 0x100 | (n << 25);
    sprite.attr &= ~0xc00;
    sprite.tile = (sprite.tile & ~0xf000) | 0x1000;
    for (i = 0; i < board->unk5A0; i++) {
        location = board->unk596[i];
        if (location.area == 11) {
            location.index = (u16)func_ov020_021bdc34(location.player, location.index);
            if (Ov020_IsHandIndexInView(&board->hands[location.player], location.index) == 0) {
                continue;
            }
        }
        func_ov020_02268c9c(&p, board, location.player, location.area, location.index);
        pos = p;
        sprite.attr = (sprite.attr & 0xfe00ff00) | ((pos.y - 16) & 0xff) |
                (((pos.x - 16) & 0x1ff) << 16);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
    }
}
