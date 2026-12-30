#include "game/main_shared.h"
#include "game/ov000_shared.h"
#include "game/scene2d.h"
#include "nitro/vec.h"

#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)

typedef struct {
    int unk0;
    int unk4;
    char pad8[0x4c];
} Ov000ObjView;

typedef struct {
    Ov000ObjView unk0[1];
    char pad54[4];
    Ov000Unk *unk58[2];
    char pad60[0x28];
    CellAnimation *unk88;
    char pad8c[0x14];
    u32 unka0_0 : 4;
    u32 unka0_4 : 8;
    u32 unka0_12 : 20;
    u8 unka4;
} Struct_ov002_02261ca4;

struct SoundEntry;

extern Struct_ov002_02261ca4 data_ov002_02261ca4;
extern int data_ov002_02261ca0;
extern Vec3 data_ov002_02261b84;
extern const short gSinCosTable[];

extern int Ov000_IsFadeOver(void);
extern int func_ov000_021b8c68(Ov000Unk *obj);
extern unsigned int func_ov000_021b8cb0(Ov000Unk *obj);
extern void Ov000_FadeOut(int white, int frames);
extern int func_0201c010(int arg0, void *arg1, Main_0201c010 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);
extern void func_ov000_021b81f4(void);
extern void func_ov000_021b8c98(Ov000Unk *obj, unsigned int value);
extern void func_ov000_021b8c80(Ov000Unk *obj, u32 value);
extern void func_ov000_021b8cec(Ov000Unk *obj);
extern void func_02037754(Vec3 *);
extern void func_0203777c(Vec3 *);
extern void NNS_G3dGlbFlushP(void);
extern void func_0203a024(Ov000Obj *obj);
extern void NNS_G3dGeFlushBuffer(void);
extern void Ov000_UpdateScreens(void);

int func_ov002_0225e360(void)
{
    Struct_ov002_02261ca4 *work = &data_ov002_02261ca4;
    int state = work->unka4;

    switch (state) {
    case 0:
        if (Ov000_IsFadeOver()) {
            state++;
        }
        break;
    case 1: {
        Ov000Unk *obj = work->unk58[0];

        if (func_ov000_021b8c68((Ov000Unk *)obj) == 0x12c000) {
            Sound_PlayEffect(0x5c, -1, 0, 1);
        } else if (func_ov000_021b8c68((Ov000Unk *)obj) == 0x16a000) {
            Sound_PlayEffect(0x5d, -1, 0, 1);
        }
        if (func_ov000_021b8cb0((Ov000Unk *)obj) == 2) {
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
        Main_0201c010 pos;
        int angle = data_ov002_02261ca0 * 0x4000 / 255;
        int offset = 0x80000 - gSinCosTable[(angle >> 4) * 2] * 0x80;

        data_ov002_02261ca0++;
        if (data_ov002_02261ca0 > 0xff) {
            data_ov002_02261ca0 = 0xff;
        }
        sprite = work->unk88;
        pos.x = offset + 0x80000;
        pos.y = 0x60000;
        CellAnimation_SetActive(sprite, 1);
        func_0201c010((int)2, sprite->cell, &pos, 0, 0, 0, 0x12, 0, 0, 0, 0, 0);
        NNS_G2dTickCellAnimation(sprite, 0x1000);
    }

    func_ov000_021b81f4();
    {
        int i;

        for (i = 0; i < 2; i++) {
            Ov000Unk *obj = work->unk58[i];

            func_ov000_021b8c98((Ov000Unk *)obj, 1);
            switch (i) {
            case 0:
            case 1:
                func_ov000_021b8c80((Ov000Unk *)obj, 0);
                break;
            }
            func_ov000_021b8cec((Ov000Unk *)obj);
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
            func_0203a024((Ov000Obj *)&work->unk0[i]);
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
