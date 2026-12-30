#include <nitro/mi.h>
#include "../game/sprite_cell.h"
#include "../game/ov021_shared.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);
extern Sprite *func_02005fe8(int engine, int order);
extern BOOL Wireless_HasActivity(void);
extern int Wireless_GetLinkLevel(void);

static inline void SetSpritePosition(Sprite *sprite, int x, int y) {
    sprite->attr01 = (sprite->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov021_022761e8(int arg0, int x, int y, int arg3) {
    Sprite sprite;
    Ov021SceneState *work = &data_ov021_02277100;
    int left;
    int i;
    int j;

    CellAnimation_SetFrame(work->unk194[1].unk10[0], arg0);
    sprite.attr01 = 0xc0002000;
    sprite.attr2 = 0x4800;
    sprite.attr2 = (sprite.attr2 & ~0x3ff) | ((0x12c00 + arg0 * 0x1000) / 128);
    SetSpritePosition(&sprite, x + (arg0 != 0 ? 0x40 : -0x70), y - 0x14);
    MIi_CpuCopy16(&sprite, func_02005fe8(arg3, 0), 6);

    sprite.attr01 = (sprite.attr01 & 0x3fff3fff) | 0x80004000;
    sprite.attr01 &= ~0x2000;
    sprite.attr01 &= ~0xc00;
    sprite.attr2 &= ~0xf000;
    left = x + (arg0 != 0 ? 0 : 4);
    for (i = 0; i < 4; i++) {
        sprite.attr2 = (sprite.attr2 & ~0x3ff) | ((0x15000 + arg0 * 0x400 + i * 0x100) / 128);
        SetSpritePosition(&sprite, left - work->unk6c[arg0] / 2 + i * 32, y - 0x10);
        MIi_CpuCopy16(&sprite, func_02005fe8(arg3, 0), 6);
    }
    for (j = 0; j < 4; j++) {
        sprite.attr2 = (sprite.attr2 & ~0x3ff) | ((0x15800 + arg0 * 0x400 + j * 0x100) / 128);
        SetSpritePosition(&sprite, left - work->unk74[arg0] / 2 + j * 32, y + 6);
        MIi_CpuCopy16(&sprite, func_02005fe8(arg3, 0), 6);
    }
    if (arg0 != 0 && Wireless_HasActivity()) {
        sprite.attr2 = ((0x14c00 + Wireless_GetLinkLevel() * 0x100) / 128) | 0x5800;
        sprite.attr01 = (((x + 0x60) & 0x1ff) << 16) | (((y - 0x14) & 0xff) | 0x40002000);
        MIi_CpuCopy16(&sprite, func_02005fe8(arg3, 0), 6);
    }
    func_ov021_02276cf8(&work->unk194[1], arg3, x, y, 2, 0);
}
