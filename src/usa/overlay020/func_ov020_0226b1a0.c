#include "../game/sprite_cell.h"
#include "../game/scene2d.h"
#include "nnsys/g2d.h"
#include "../game/ov020_status.h"
#include "../game/angle_tables.h"
#include "../game/ov020_duel_info.h"

typedef struct OamManager OamManager;
extern OamManager data_ov020_02280734;

extern int rand(void);
extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);
extern void func_02041460(int *matrix, int x, int y);

void func_ov020_0226b1a0(Ov020DuelStatus *self, int side) {
    int digits[7];
    int matrix[4];
    Sprite sprite;
    int x, y, offset, scale, wave, n, i;

    if (self->changeTimer == 0 || self->changeMode == 5 || self->change[side] == 0) {
        return;
    }
    x = side == (gOv020_DuelInfo.localPlayer ^ 1) ? 0xc0 : 0x40;
    y = self->changeMode == 4 ? 0x50 : 0x30;
    scale = 0;
    wave = 0;
    if (self->changeTimer > 0x80) {
        offset = (self->changeTimer - 0x80) / 8;
        switch (self->changeMode) {
        case 0:
            y += offset / 2;
            break;
        case 1:
            scale = 1;
            break;
        case 2:
        case 4:
            x += rand() % 3 - 1;
            offset = 0;
            wave = 1;
            break;
        case 3:
            y -= offset / 2;
            break;
        }
        G2x_SetBlendAlpha_(&REG_BLDCNT, 0, 0x3f, 16 - offset, offset);
    } else if (self->changeTimer == 0x80) {
        G2x_SetBlendAlpha_(&REG_BLDCNT, 0, 0x3f, 16, 0);
    } else {
        offset = (0x80 - self->changeTimer) / 8;
        switch (self->changeMode) {
        case 0:
            y -= offset / 2;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            y += offset / 2;
            break;
        }
        G2x_SetBlendAlpha_(&REG_BLDCNT, 0, 0x3f, 16 - offset, offset);
    }
    n = 0;
    offset = self->change[side] >= 0 ? self->change[side] : -self->change[side];
    do {
        digits[n++] = offset % 10;
        offset /= 10;
    } while (offset != 0);
    digits[n] = 10 + (self->change[side] > 0 ? 1 : 0);
    digits[n + 1] = -1;
    sprite.attr01 = 0x8000a400;
    sprite.attr2 = 0;
    x += (n + 1) * 16 / 2;
    for (i = 0; i < n + 1; i++) {
        int t = self->changeTimer - 0xc0 + i * 12;

        x -= 16;
        if (t <= 0) {
            t = 0;
        }
        sprite.attr2 = (sprite.attr2 & ~0x3ff) | ((0x5080 + (digits[i] << 9)) / 32);
        sprite.attr01 &= 0xc1fffcff;
        if (scale) {
            int s;

            if (t > 64) {
                continue;
            }
            s = 0x1000 - t * 0x1000 / 128;
            func_02041460(matrix, s, s);
            sprite.attr01 = (sprite.attr01 & 0xfe00ff00) | ((y - 16) & 0xff) | (((x - 8) & 0x1ff) << 16);
            sprite.attr01 = (sprite.attr01 & 0xc1fffcff) | 0x300 |
                    (NNS_G2dEntryOamManagerAffine(&data_ov020_02280734, matrix) << 25);
        } else if (wave) {
            if (t > 64) {
                continue;
            }
            sprite.attr01 = (sprite.attr01 & 0xfe00ff00) |
                    ((y - ((gSinCosTable[((t * 0x8000 / 64) >> 4) * 2] << 4) >> 12)) & 0xff) |
                    ((x & 0x1ff) << 16);
        } else {
            sprite.attr01 = (sprite.attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
        }
        NNS_G2dEntryOamManagerOam(&data_ov020_02280734, &sprite, 1);
    }
}
