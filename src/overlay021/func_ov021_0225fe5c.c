#include "game/ov000_story.h"
#include "game/ov021_shared.h"
#include "game/shared_scene.h"
#include "game/sprite_cell.h"

extern int data_ov021_02262064[2];

extern Point func_ov021_02260574(int arg0);
extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);
extern void func_ov021_02261ebc(Ov021_02261ebc *arg0, void *arg1, int x, int y, int arg4, int arg5);
extern Sprite *func_020060f0(int engine, int order);
extern void MIi_CpuCopy16(const void *src, void *dst, int size);
extern void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

void func_ov021_0225fe5c(void) {
    Ov021SceneState *work = &data_ov021_022622e0;
    Point pos[2];
    u16 palette[16];
    int plane;
    int side;
    int i;
    int j;
    int index;
    int level;

    for (i = 0; i < 2; i++) {
        Point point = func_ov021_02260574(i);

        pos[i].x = point.x;
        pos[i].y = point.y;
    }
    switch (work->unk4) {
    case 0x11: {
        int offset = 0x100 - work->unk8;

        pos[0].x -= offset;
        pos[1].x += offset;
        break;
    }
    case 0x12:
    case 0x13:
        break;
    case 0x14: {
        int k;

        for (k = 0; k < 2; k++) {
            int y = data_ov021_02262064[work->unk54 ^ k] - work->unk58 * 256;
            pos[k].y = ((0x100 - work->unk8) * pos[k].y + work->unk8 * y) >> 8;
        }
        break;
    }
    case 0x15:
    case 0x16:
        pos[0].y = data_ov021_02262064[work->unk54] - work->unk58 * 256;
        pos[1].y = data_ov021_02262064[1 - work->unk54] - work->unk58 * 256;
        break;
    default:
        return;
    }

    {
        Sprite sprite;

        sprite.attr01 = 0x80004000;
        sprite.attr2 = 0x400;
        if (work->unk58 > 0) {
            plane = 2;
            if ((pos[0].y + pos[1].y) / 2 < -0x18) {
                pos[0].y += 0x100;
                pos[1].y += 0x100;
                plane = 1;
            }
        } else {
            plane = 1;
            if ((pos[0].y + pos[1].y) / 2 > 0xd8) {
                pos[0].y -= 0x100;
                pos[1].y -= 0x100;
                plane = 2;
            }
        }

        for (side = 0; side < 2; side++) {
            CellAnimation_SetFrame((&work->unk194)[2].unk10[0], side);
            func_ov021_02261ebc(&(&work->unk194)[2], (void *)plane, pos[side].x, pos[side].y, 1, 0);
            for (j = 0; j < 4; j++) {
                int sx;
                sprite.attr2 = (sprite.attr2 & ~0x3ff) | ((0x16400 + side * 0x400 + j * 0x100) / 128);
                sx = j * 32 + (pos[side].x - ((int *)work->pad90)[side] / 2);
                sprite.attr01 = (sprite.attr01 & 0xfe00ff00) | ((pos[side].y - 8) & 0xff) | ((sx & 0x1ff) << 16);
                MIi_CpuCopy16(&sprite, func_020060f0(plane, 0), 6);
            }
        }
    }

    if (work->unk7c != 0) {
        return;
    }
    if (work->unk4 != 0x12) {
        if (work->unk4 != 0x13) {
            return;
        }
        if (work->unk8 & 0x20) {
            return;
        }
    }
    index = work->unk54 ^ (work->unk58 < 0 ? 1 : 0);
    CellAnimation_SetFrame((&work->unk194)[3].unk10[0], 0);
    func_ov021_02261ebc(&(&work->unk194)[3], (void *)plane, pos[index].x, pos[index].y, 1, 0);

    level = (gSharedState.frame & 0x1f) - 0x10;
    if (level < 0) {
        level = -level;
    }
    level = 0x100 - level * 16;
    for (i = 0; i < 16; i++) {
        int color = ((u16 *)work->pad9C)[i];
        int r = color & 0x1f;
        int g = (color & 0x3e0) >> 5;
        int b = (color & 0x7c00) >> 10;

        r = ((r - 0x1f) * level >> 8) + 0x1f;
        g = ((g - 0x1f) * level >> 8) + 0x1f;
        b = ((b - 0x1f) * level >> 8) + 0x1f;
        palette[i] = r | (g << 5) | (b << 10);
    }
    MIi_CpuCopyFast(palette, (void *)0x5000240, 0x20);
    MIi_CpuCopyFast(palette, (void *)0x5000640, 0x20);
}
