#include "../game/sprite_cell.h"
#include "../game/scene2d.h"
#include "nnsys/g2d.h"
#include "../game/angle_tables.h"
#include "../game/ov020_board.h"
#include "../game/ov020_oam.h"

extern Ov020SmallCardCache data_ov020_022807a0;

extern void MTX_Rot22_(int *matrix, int a, int b);
extern void MTX_ScaleApply22(int *in, int *out, int m01, int m23);
extern int func_ov020_022571ac(Ov020SmallCardCache *cache, int cardId);
extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);

static inline void setSprite(Sprite *sprite, int x, int y, u32 flags, int affine, u32 tile, int priority) {
    switch (flags) {
    case 0x100:
    case 0x300:
        sprite->attr01 = (y & 0xff) | ((affine << 25) | 0x2000) | 0x80000000 | ((x & 0x1ff) << 16) | flags;
        break;
    default:
        sprite->attr01 = ((x & 0x1ff) << 16) | ((y & 0xff) | 0x80002000) | flags;
        break;
    }
    sprite->attr2 = tile | (priority << 10);
}

void func_ov020_02256af4(Ov020BoardCard *card) {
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
    tile = (u32)func_ov020_022571ac(&data_ov020_022807a0, (card->flip + 4) % 16 < 8 ? 0 : card->cardId) >> 7;
    setSprite(&sprite, x, y, flags, affine, tile, 2 - (Ov020_GetCardAnimationBusyValue((Ov020BoardCard *)card) > 0));
    if (card->flashTicks != 0) {
        int weight = card->flashTicks - 16;

        if (weight < 0) {
            weight = -weight;
        }
        sprite.attr01 = (sprite.attr01 & ~0xc00) | 0x400;
        sprite.attr2 &= ~0xf000;
        G2x_SetBlendAlpha_(&REG_DB_BLDCNT, 0, 0x3f, weight, 16 - weight);
    }
    NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
}
