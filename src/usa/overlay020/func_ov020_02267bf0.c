#include "../game/sprite_cell.h"
#include "../game/scene2d.h"
#include "nnsys/g2d.h"
#include "../game/ov020_oam.h"
#include "../game/ov020_shared.h"
#include "../game/save.h"
#include "../game/shared_scene.h"

#ifndef DB_OBJ_PALETTE
#define DB_OBJ_PALETTE(n) ((u16 *)(0x05000600 + (n) * PALETTE_SIZE))
#endif

extern const char data_ov020_0227b684[];

extern unsigned int Touch_IsHeld(void);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern void func_02041460(int *matrix, int x, int y);
extern int func_ov020_02268964(Ov020_022834ac *menu, int action);

void func_ov020_02267bf0(Ov020_022834ac *menu) {
    Sprite sprite;
    int x;
    int j;
    int i;
    int frame;

    for (j = 0; j < 5; j++) {
        menu->ages[j]++;
    }
    x = gSave.unk4_3 ? 0xd0 : 0;
    sprite.attr01 = 0xc0004000;
    sprite.attr2 = 0x1400;
    if (menu->active != 0 && data_ov020_022806e8.unkA8 == 1 &&
            (!Touch_IsHeld() || menu->pressed != 0)) {
        u16 colors[16];
        int fade;
        int y = menu->current * 0x24;

        sprite.attr01 = (sprite.attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
        sprite.attr2 = (sprite.attr2 & ~0x3ff) | 0x28;
        NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        fade = (gSharedState.frame & 0x1f) - 0x10;
        if (fade < 0) {
            fade = -fade;
        }
        fade = 0x100 - fade * 16;
        for (j = 0; j < 16; j++) {
            int color = menu->unk74[j];
            int r = color & 0x1f;
            int g = (color & 0x3e0) >> 5;
            int b = (color & 0x7c00) >> 10;

            r = ((r - 0x1f) * fade >> 8) + 0x1f;
            g = ((g - 0x1f) * fade >> 8) + 0x1f;
            b = ((b - 0x1f) * fade >> 8) + 0x1f;
            colors[j] = r | (g << 5) | (b << 10);
        }
        MIi_CpuCopyFast(colors, DB_OBJ_PALETTE(1), sizeof(colors));
    }
    sprite.attr01 |= 0x2000;
    for (i = 0; i < 5; i++) {
        if (menu->actions[i] >= 0 && menu->unk54[i] != 0) {
            int tile;
            int palette;

            frame = 0;
            if (menu->unk54[i] >= 4) {
                if (menu->current == i && (menu->pressed != 0 || menu->timer != 0)) {
                    frame = 1 - menu->timer / 2 % 2;
                }
                sprite.attr01 = sprite.attr01 & 0xc1fffcff;
            } else {
                int matrix[4];

                func_02041460(matrix, 0x1000, 4 / menu->unk54[i] << 12);
                sprite.attr01 = (sprite.attr01 & 0xc1fffcff) | 0x100 |
                    (NNS_G2dEntryOamManagerAffine(&gOv020_BoardOamManager, matrix) << 25);
            }
            sprite.attr01 = (sprite.attr01 & 0xfe00ff00) | ((i * 0x24) & 0xff) | ((x & 0x1ff) << 16);
            tile = (func_ov020_02268964(menu, menu->actions[i]) + frame * 0x800) / 128;
            sprite.attr2 = (sprite.attr2 & ~0x3ff) | tile;
            palette = data_ov020_0227b684[menu->actions[i]];
            sprite.attr01 &= ~0xc00;
            sprite.attr2 = (sprite.attr2 & ~0xf000) | (palette << 12);
            NNS_G2dEntryOamManagerOam(&gOv020_BoardOamManager, &sprite, 1);
        }
    }
}
