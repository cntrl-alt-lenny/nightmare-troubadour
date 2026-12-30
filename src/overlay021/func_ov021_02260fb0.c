#include "game/ov021_shared.h"
#include "game/scene2d.h"

typedef struct {
    u32 attr;
    u16 tile;
} SpriteView;

#define REG_MOSAIC_OBJ (*(volatile u8 *)0x0400004d)

extern Ov021SceneState data_ov021_022622e0;
extern void *func_020060f0(int arg0, int arg1);
extern void func_ov021_02261ebc(Ov021_02261ebc *arg0, void *arg1, int x, int y, int arg4, int arg5);

static inline void SetObjMosaic(int size) {
    REG_MOSAIC_OBJ = size | (size << 4);
}

static inline void SetSpritePosition(SpriteView *sprite, int x, int y) {
    sprite->attr = (sprite->attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov021_02260fb0(void) {
    int lit = 0;
    int i;
    int x;
    SpriteView sprite;
    Ov021SceneState *work = &data_ov021_022622e0;

    switch (work->unk4) {
    case 2:
        break;
    case 3:
        sprite.attr = 0x80005000;
        sprite.tile = 0x1000;
        if (work->unk8 < 0x20) {
            SetObjMosaic(5 - work->unk8 / 8);
        } else if (work->unk8 < 0x1e0) {
            SetObjMosaic(0);
            lit = (work->unk8 >= 0x40 && work->unk8 < 0x80) || (work->unk8 >= 0xc0 && work->unk8 < 0x100);
        } else {
            SetObjMosaic((work->unk8 - 0x1e0) / 8 + 1);
        }
        x = 0x80 - work->unk8c / 2;
        for (i = 0; i < 4; i++) {
            sprite.tile = (sprite.tile & ~0x3ff) | ((0x16000 + i * 0x100) / 128);
            SetSpritePosition(&sprite, x + i * 32, 0x58);
            MIi_CpuCopy16(&sprite, func_020060f0(1, 0), 6);
        }
        break;
    case 4:
        break;
    default:
        return;
    }
    func_ov021_02261ebc(&work->unk194, (void *)1, 0x60, 0x40, 3, lit);
}
