#include "../game/sprite_cell.h"
#include "../game/scene2d.h"
#include "../game/ov020_card_search.h"
#include "nnsys/g2d.h"
#include "../game/ov020_position.h"
#include "../game/ov020_board.h"
#include "../game/angle_tables.h"
#include "../game/ov020_oam.h"

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
} Ov020Location;

typedef struct {
    Ov020BoardEntries entries;
    char pad578[8];
    int unk580;
    char pad584[0x12];
    Ov020Location unk596[5];
    int unk5A0;
    int unk5A4;
} Ov020Board;

extern int Ov020_ScrollHandToCard(Ov020HandView *hand, int index);
extern int Ov020_IsHandIndexInView(Ov020HandView *hand, int index);
extern void MTX_Rot22_(int *matrix, int a, int b);
extern void MTX_ScaleApply22(int *in, int *out, int m01, int m23);
extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);

void func_ov020_02264020(Ov020Board *board) {
    int i;
    Ov020Location fading, location;
    Sprite sprite;
    Ov020Point hpos, pos, hp, p;
    int temp[4], scaled[4], matrix[4];
    int n, angle, scale;

    if (board->unk5A0 == 0 && board->unk5A4 == 0) {
        return;
    }
    sprite.attr01 = 0x80002100;
    sprite.attr2 = 0x1504;
    if (board->unk5A4 != 0) {
        fading = board->unk596[board->unk5A0];
        if (fading.area == 11) {
            fading.index = (u16)Ov020_FindInHand(fading.player, fading.index);
            Ov020_ScrollHandToCard(&board->entries.hands[fading.player], fading.index);
        }
        func_ov020_02266930(&hp, &board->entries, fading.player, fading.area, fading.index);
        hpos = hp;
        n = board->unk5A4;
        scale = n < 16 ? n : 16;
        angle = ((-(board->unk580 + (32 - n)) & 0xff) << 8) >> 4;
        MTX_Rot22_(temp, gSinCosTable[angle * 2], gSinCosTable[angle * 2 + 1]);
        n = (board->unk5A4 << 10) / 32 + 0xc00;
        MTX_ScaleApply22(temp, scaled, n, n);
        sprite.attr01 = (sprite.attr01 & 0xfe00ff00) | ((hpos.y - 32) & 0xff) |
                (((hpos.x - 32) & 0x1ff) << 16);
        sprite.attr2 = (sprite.attr2 & ~0xf000) | 0x1000;
        sprite.attr01 = (sprite.attr01 & ~0xc00) | 0x400;
        n = NNS_G2dEntryOamManagerAffine(&gOv020_BoardOamManager, scaled);
        sprite.attr01 = (sprite.attr01 & 0xc1fffcff) | 0x300 | (n << 25);
        G2x_SetBlendAlpha_(&REG_DB_BLDCNT, 0, 63, scale, 16 - scale);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
    }
    angle = ((-board->unk580 & 0xff) << 8) >> 4;
    MTX_Rot22_(matrix, gSinCosTable[angle * 2], gSinCosTable[angle * 2 + 1]);
    n = NNS_G2dEntryOamManagerAffine(&gOv020_BoardOamManager, matrix);
    sprite.attr01 = (sprite.attr01 & 0xc1fffcff) | 0x100 | (n << 25);
    sprite.attr01 &= ~0xc00;
    sprite.attr2 = (sprite.attr2 & ~0xf000) | 0x1000;
    for (i = 0; i < board->unk5A0; i++) {
        location = board->unk596[i];
        if (location.area == 11) {
            location.index = (u16)Ov020_FindInHand(location.player, location.index);
            if (Ov020_IsHandIndexInView(&board->entries.hands[location.player], location.index) == 0) {
                continue;
            }
        }
        func_ov020_02266930(&p, &board->entries, location.player, location.area, location.index);
        pos = p;
        sprite.attr01 = (sprite.attr01 & 0xfe00ff00) | ((pos.y - 16) & 0xff) |
                (((pos.x - 16) & 0x1ff) << 16);
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
    }
}
