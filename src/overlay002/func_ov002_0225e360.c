typedef unsigned char u8;
typedef unsigned int u32;

#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)

typedef struct {
    int x;
    int y;
} Vec2;

typedef struct {
    int x, y, z;
} Vec;

typedef struct {
    int unk0;
} Animation;

typedef struct {
    Animation *unk0;
    u32 unk4_0 : 1;
    u32 unk4_1 : 2;
    u32 unk4_3 : 1;
    int unk8;
} Unk021b8cec;

typedef struct {
    int unk0;
    int unk4;
    char pad8[0x4c];
} Ov000Obj;

typedef struct {
    char pad0[0x2c];
    void *unk2c;
} CellAnimation;

typedef struct {
    Ov000Obj unk0[1];
    char pad54[4];
    Unk021b8cec *unk58[2];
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
extern Vec data_ov002_02261b84;
extern const short gSinCosTable[];

extern int Ov000_IsFadeOver(void);
extern int func_ov000_021b8c68(Unk021b8cec *obj);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern unsigned int func_ov000_021b8cb0(Unk021b8cec *obj);
extern void Ov000_FadeOut(int white, int frames);
extern void CellAnimation_SetActive(CellAnimation *sprite, int active);
extern int func_0201c010(void *arg0, void *arg1, Vec2 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);
extern void NNS_G2dTickCellAnimation(CellAnimation *animation, int step);
extern void func_ov000_021b81f4(void);
extern void func_ov000_021b8c98(Unk021b8cec *obj, unsigned int value);
extern void func_ov000_021b8c80(Unk021b8cec *obj, u32 value);
extern void func_ov000_021b8cec(Unk021b8cec *obj);
extern void func_02037754(Vec *);
extern void func_0203777c(Vec *);
extern void NNS_G3dGlbFlushP(void);
extern void func_0203a024(Ov000Obj *obj);
extern void NNS_G3dGeFlushBuffer(void);
extern void SpriteList_Send(int);
extern void SpriteList_Clear(int);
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
        Unk021b8cec *obj = work->unk58[0];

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
        Vec2 pos;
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
        func_0201c010((void *)2, sprite->unk2c, &pos, 0, 0, 0, 0x12, 0, 0, 0, 0, 0);
        NNS_G2dTickCellAnimation(sprite, 0x1000);
    }

    func_ov000_021b81f4();
    {
        int i;

        for (i = 0; i < 2; i++) {
            Unk021b8cec *obj = work->unk58[i];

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
            Vec scale = data_ov002_02261b84;
            Vec pos = {0, 0, 0};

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
