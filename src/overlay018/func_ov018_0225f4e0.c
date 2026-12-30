typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int x;
    int y;
} Vec2;

typedef struct {
    u8 pad0[8];
    int unk8;
    u8 padc[0x20];
} AnimationControl;

typedef struct {
    AnimationControl control;
    void *unk2c;
} CellAnimation;

typedef struct {
    u32 unk0_0 : 3;
    u32 unk0_3 : 4;
    u32 unk0_7 : 9;
    u32 unk0_16 : 9;
    u32 unk0_25 : 7;
    u8 pad4[2];
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 pad9[3];
    u32 unkc_0 : 1;
    u32 unkc_1 : 2;
    u32 unkc_3 : 29;
} Ov000Item;

typedef struct {
    char pad0[0x2c4];
    u32 unk2c4_0 : 21;
    u32 unk2c4_21 : 4;
    u32 unk2c4_25 : 7;
    u32 unk2c8_0 : 8;
    u32 unk2c8_8 : 1;
    u32 unk2c8_9 : 16;
    u32 unk2c8_25 : 7;
    u16 unk2cc;
} Struct_ov018_022602c0;

extern CellAnimation *data_ov018_02260380[];
extern Struct_ov018_022602c0 data_ov018_022602c0;
extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);
extern char *func_ov000_021b6458(Ov000Item *self);
extern void CellAnimation_SetFrame(CellAnimation *sprite, u16 frame);
extern unsigned int NNS_G2dGetAnimCtrlCurrentFrame(AnimationControl *control);
extern void func_0201c010(void *arg0, void *arg1, Vec2 *arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11);

int func_ov018_0225f4e0(Ov000Item *item)
{
    Struct_ov018_022602c0 *state = &data_ov018_022602c0;
    int arg8 = 0;
    int arg9 = 0;
    CellAnimation *sprite = data_ov018_02260380[item->unk6];
    int frame = item->unk7;
    int selected = 0;
    Vec2 pos;

    pos.x = item->unk0_7 << 12;
    pos.y = item->unk0_16 << 12;
    if (item->unk0_3 == 1) {
        selected = 1;
    }
    if (item->unk7 != 0xff) {
        G2d_ApplyCellFrame(sprite, frame);
    } else {
        int *active = &sprite->control.unk8;
        int mode = item->unkc_1;
        u32 current;

        *active = 0;
        if (func_ov000_021b6458(item)) {
            mode = 1;
        } else if (state->unk2c4_21 != item->unk8) {
            CellAnimation_SetFrame(sprite, 0);
        }
        current = NNS_G2dGetAnimCtrlCurrentFrame(&sprite->control);
        switch (mode) {
        case 0:
            break;
        case 1:
            if (current != 2) {
                *active = 1;
            } else {
                mode = 0;
            }
            break;
        case 2:
            if (current != 0) {
                *active = 1;
            } else {
                mode = 0;
            }
            break;
        }
        item->unkc_1 = mode;
    }
    if (item->unkc_0) {
        arg8 = 0x4000;
        arg9 = 0x200;
    }
    if (selected) {
        pos.y += 0x1000;
    }
    if (item->unk8 == 4) {
        if (selected) {
            CellAnimation_SetFrame(sprite, 5);
        } else {
            CellAnimation_SetFrame(sprite, 3);
        }
    }
    func_0201c010((void *)1, sprite->unk2c, &pos, 0, 0, 0, 0x10, 1, arg8, arg9, 0, 0);
    return 0;
}
