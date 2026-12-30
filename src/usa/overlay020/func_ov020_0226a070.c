#include "../game/sprite_cell.h"
#include "../game/scene2d.h"
#include "nnsys/g2d.h"
#include "../game/ov020_status.h"
#include "../game/shared_scene.h"

typedef struct OamManager OamManager;

extern OamManager data_ov020_02280734;
extern void func_02041460(int *matrix, int x, int y);
extern void func_ov020_0226bf50(void *unused, int kind, int number);
extern void Blend_SetWeightsAndBrightness(volatile u16 *reg, int topPlanes, int bottomPlanes,
        int topWeight, int bottomWeight, int brightness);

static inline void set_window_planes(volatile u16 *reg, int planes, int effect) {
    u32 value = (*reg & ~0x3f) | planes;

    if (effect) {
        value |= 0x20;
    }
    *reg = value;
}

static inline void set_position(Sprite *sprite, int x, int y) {
    sprite->attr01 = (sprite->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov020_0226a070(Ov020DuelStatus *self) {
    int matrix[4];
    Sprite sprite;
    int amount;

    if (self->enabled == 0) {
        return;
    }
    amount = self->resultBanner;
    if (amount == 0) {
        return;
    }
    if (self->slide * 4 <= amount) {
        amount = self->slide * 4;
    }
    if (amount > 16) {
        amount = 16;
    }
    func_02041460(matrix, 0x1000, 0x10000 / (amount > 1 ? amount : 1));
    sprite.attr01 = 0xc0006100 | (NNS_G2dEntryOamManagerAffine(&data_ov020_02280734, matrix) << 25);
    sprite.attr2 = 0;
    if (self->resultBanner <= 48) {
        int offset = (16 - self->resultBanner % 16) * 256 / 16;
        int i;

        for (i = 0; i < 3; i++) {
            sprite.attr2 = (sprite.attr2 & ~0x3ff) | ((0x5080 + i * 0x800) / 32);
            if (self->resultBanner >= 16) {
                set_position(&sprite, 32 + i * 64, 0x50);
                NNS_G2dEntryOamManagerOam(&data_ov020_02280734, &sprite, 1);
            }
            set_position(&sprite, 32 + i * 64 - offset, 0x50);
            NNS_G2dEntryOamManagerOam(&data_ov020_02280734, &sprite, 1);
            set_position(&sprite, 32 + i * 64 + offset, 0x50);
            NNS_G2dEntryOamManagerOam(&data_ov020_02280734, &sprite, 1);
        }
    } else {
        int i;

        if (self->resultBanner == 49) {
            func_ov020_0226bf50(self, gSharedState.duelResult, 1);
        }
        if (self->resultBanner < 64) {
            sprite.attr01 = (sprite.attr01 & ~0xc00) | 0x400;
            sprite.attr2 &= ~0xf000;
        }
        for (i = 0; i < 3; i++) {
            set_position(&sprite, 32 + i * 64, 0x50);
            sprite.attr2 = (sprite.attr2 & ~0x3ff) | ((0x5080 + i * 0x800) / 32);
            NNS_G2dEntryOamManagerOam(&data_ov020_02280734, &sprite, 1);
        }
    }
    if (amount != 0) {
        set_window_planes(&REG_WININ, 0x1f, 1);
        set_window_planes(&REG_WINOUT, 0x1f, 0);
        REG_DISPCNT = (REG_DISPCNT & ~0xe000) | 0x2000;
        REG_WIN0H = 0x1ff;
        REG_WIN0V = (((96 - amount) << 8) & 0xff00) | ((96 + amount) & 0xff);
        if (self->resultBanner > 48 && self->resultBanner < 64) {
            Blend_SetWeightsAndBrightness(&REG_BLDCNT, 0x2f, 1, 16,
                    64 - self->resultBanner, -12);
        } else {
            G2x_SetPlaneBrightness(&REG_BLDCNT, 0x2f, -12);
        }
    } else {
        REG_DISPCNT &= ~0xe000;
        REG_BLDCNT = 0;
    }
    self->resultBanner += 2;
}
