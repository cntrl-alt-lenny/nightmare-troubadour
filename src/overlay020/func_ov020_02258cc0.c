#include "game/ov020_board.h"

typedef struct OamManager OamManager;
typedef struct Unk_02282b80 Unk_02282b80;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocationView;

typedef struct {
    char active;
    char extraRotation;
    char angle;
    char flip;
    short moveTicks;
    short x;
    short y;
    Ov020BoardLocationView location;
    int cardId;
    int flashTicks;
} Ov020BoardCardView;

typedef struct {
    u32 attr;
    u16 tile;
} Sprite;

extern int gOv020_CardRotationAffines[2];
extern const short gSinCosTable[];
extern OamManager gOv020_BoardOamManager;
extern Unk_02282b80 data_ov020_02282b80;

extern void MTX_Rot22_(int *matrix, int a, int b);
extern void MTX_ScaleApply22(int *in, int *out, int m01, int m23);
extern int NNS_G2dEntryOamManagerAffine(OamManager *s, int *values);
extern u32 func_ov020_02259378(Unk_02282b80 *cache, int cardId);
extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);
extern int NNS_G2dEntryOamManagerOam(OamManager *manager, const Sprite *entries, int count);

static inline void setSprite(Sprite *sprite, int x, int y, u32 flags, int affine, u32 tile, int priority) {
    switch (flags) {
    case 0x100:
    case 0x300:
        sprite->attr = (y & 0xff) | ((affine << 25) | 0x2000) | 0x80000000 | ((x & 0x1ff) << 16) | flags;
        break;
    default:
        sprite->attr = ((x & 0x1ff) << 16) | ((y & 0xff) | 0x80002000) | flags;
        break;
    }
    sprite->tile = tile | (priority << 10);
}

void func_ov020_02258cc0(Ov020BoardCardView *card) {
    int matrix[4];
    int scaled[4];
    Sprite sprite;
    u32 tile;
    u32 flags;
    int affine;
    int x;
    int y;

    if (card->active == 0) {
        return;
    }
    if (card->flip % 8 == 4) {
        return;
    }
    x = card->x - 16;
    y = card->y - 16;
    flags = 0;
    affine = 0;
    if (card->angle % 8 == 0 && card->flip == card->location.faceUp * 8) {
        switch (card->angle) {
        case 16:
            flags |= 0x30000000;
            x++;
            y++;
            break;
        case 8:
            flags |= 0x100;
            affine = gOv020_CardRotationAffines[0];
            break;
        case 24:
            flags |= 0x100;
            affine = gOv020_CardRotationAffines[1];
            break;
        }
    } else {
        MTX_Rot22_(matrix, gSinCosTable[((card->angle << 11) >> 4) * 2],
            gSinCosTable[((card->angle << 11) >> 4) * 2 + 1]);
        MTX_ScaleApply22(matrix, scaled, 0x1000000 / gSinCosTable[(((card->flip & 7) << 12) >> 4) * 2 + 1], 0x1000);
        flags |= 0x100;
        affine = NNS_G2dEntryOamManagerAffine(&gOv020_BoardOamManager, scaled);
    }
    tile = func_ov020_02259378(&data_ov020_02282b80, (card->flip + 4) % 16 < 8 ? 0 : card->cardId) >> 7;
    setSprite(&sprite, x, y, flags, affine, tile, 2 - (Ov020_GetCardAnimationBusyValue((Ov020BoardCard *)card) > 0));
    if (card->flashTicks != 0) {
        int weight = card->flashTicks - 16;

        if (weight < 0) {
            weight = -weight;
        }
        sprite.attr = (sprite.attr & ~0xc00) | 0x400;
        sprite.tile &= ~0xf000;
        G2x_SetBlendAlpha_((volatile unsigned short *)0x04001050, 0, 0x3f, weight, 16 - weight);
    }
    NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
}
