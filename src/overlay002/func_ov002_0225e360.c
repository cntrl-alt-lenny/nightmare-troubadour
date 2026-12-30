#include "game/main_shared.h"
#include "game/ov000_shared.h"
#include "game/scene2d.h"
#include "nitro/vec.h"
#include "game/sprite_cell.h"
#include "game/angle_tables.h"
#include "game/ov002_shared.h"
#include "game/ov000_core.h"

struct SoundEntry;

extern int data_ov002_02261ca0;
extern Vec3 data_ov002_02261b84;

extern int Ov000_IsFadeOver(void);
extern unsigned int func_ov000_021b8cb0(Ov000Unk *obj);
extern void Ov000_FadeOut(int white, int frames);
extern Sprite *func_0201c010(int engine, const SpriteCell *cell, const int *position, unsigned short affine, int doubleSize, const SpriteMatrix *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode, int mosaic);
extern void func_ov000_021b81f4(void);
extern void func_02037754(const Vec3 *src);
extern void func_0203777c(const Vec3 *src);
extern void NNS_G3dGlbFlushP(void);
extern void func_0203a024(G3dRenderObj *obj);
extern void NNS_G3dGeFlushBuffer(void);
extern void Ov000_UpdateScreens(void);

int func_ov002_0225e360(void)
{
    Ov002_02261ca4 *work = &data_ov002_02261ca4;
    int state = work->unka4;

    switch (state) {
    case 0:
        if (Ov000_IsFadeOver()) {
            state++;
        }
        break;
    case 1: {
        Ov000Unk *obj = work->unk58[0];

        if (func_ov000_021b8c68(obj) == 0x12c000) {
            Sound_PlayEffect(0x5c, -1, 0, 1);
        } else if (func_ov000_021b8c68(obj) == 0x16a000) {
            Sound_PlayEffect(0x5d, -1, 0, 1);
        }
        if (func_ov000_021b8cb0(obj) == 2) {
            state = 10;
            Ov000_FadeOut(0, 0x78);
        }
        break;
    }
    case 10:
        if (Ov000_IsFadeOver()) {
            return 1;
        }
        break;
    }
    work->unka4 = state;

    {
        CellAnimation *sprite;
        int pos[2];
        int angle = data_ov002_02261ca0 * 0x4000 / 255;
        int offset = 0x80000 - gSinCosTable[(angle >> 4) * 2] * 0x80;

        data_ov002_02261ca0++;
        if (data_ov002_02261ca0 > 0xff) {
            data_ov002_02261ca0 = 0xff;
        }
        sprite = work->unk88[0];
        pos[0] = offset + 0x80000;
        pos[1] = 0x60000;
        CellAnimation_SetActive(sprite, 1);
        func_0201c010(2, sprite->currentCell, pos, 0, 0, 0, 0x12, 0, 0, 0, 0, 0);
        NNS_G2dTickCellAnimation(sprite, 0x1000);
    }

    func_ov000_021b81f4();
    {
        int i;

        for (i = 0; i < 2; i++) {
            Ov000Unk *obj = work->unk58[i];

            func_ov000_021b8c98(obj, 1);
            switch (i) {
            case 0:
            case 1:
                func_ov000_021b8c80(obj, 0);
                break;
            }
            func_ov000_021b8cec(obj);
        }
    }
    {
        u32 i;

        for (i = 0; i < work->unka0_4; i++) {
            Vec3 scale = data_ov002_02261b84;
            Vec3 pos = {0, 0, 0};

            func_02037754(&scale);
            func_0203777c(&pos);
            NNS_G3dGlbFlushP();
            func_0203a024(&work->unk0[i]);
        }
    }
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    REG_SWAP_BUFFERS = 2;
    SpriteList_Send(1);
    SpriteList_Send(2);
    SpriteList_Clear(1);
    SpriteList_Clear(2);
    Ov000_UpdateScreens();
    return 0;
}
