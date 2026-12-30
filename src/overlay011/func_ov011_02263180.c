typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x9f4];
    u32 unk9f4_0 : 16;
    u32 unk9f4_16 : 3;
    u32 unk9f4_19 : 3;
    u32 unk9f4_22 : 3;
    u32 unk9f4_25 : 3;
    u32 unk9f4_28 : 1;
    u32 unk9f4_29 : 3;
} Ov011_0227906c;

typedef struct {
    u8 pad0[0xc9f4];
    u32 unkc9f4_0 : 16;
    u32 unkc9f4_16 : 3;
    u32 unkc9f4_19 : 3;
    u32 unkc9f4_22 : 3;
    u32 unkc9f4_25 : 3;
    u32 unkc9f4_28 : 1;
    u32 unkc9f4_29 : 3;
} Ov011_0226d06c;

extern Ov011_0227906c data_ov011_0227906c;
extern Ov011_0226d06c data_ov011_0226d06c;
extern int data_ov011_0226c2e4[];

extern int Ov000_IsFadeOver(void);
extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern unsigned int Touch_IsPressed(void);

void func_ov011_02263180(void) {
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    int index;
    int x;
    int y;

    data_ov011_0227906c.unk9f4_22 = 0;
    data_ov011_0227906c.unk9f4_25 = 0;
    if (!Ov000_IsFadeOver()) {
        return;
    }
    if (!Touch_IsHeld() && !func_02006590()) {
        return;
    }
    index = -1;
    Touch_GetPoint(&x, &y);
    if (x >= 0 && x < 0x2d && y >= 0x10 && y < 0xa0) {
        switch (data_ov011_0226c2e4[0x350]) {
        case 0:
            if ((y - 0x10) % 0x30 > 4) {
                index = (y - 0x10) / 0x30 + 1;
            }
            break;
        case 1: {
            int row = (y - 0x10) / 0x30;

            if (row == 0) {
                index = 2;
            } else if (row == 2) {
                index = 3;
            }
            break;
        }
        case 2:
            if ((y - 0x10) / 0x30 == 0) {
                index = 1;
            } else if (y >= 0x48) {
                index = 5;
            }
            break;
        }
    }
    if (index < 0) {
        return;
    }
    work->unkc9f4_22 = index;
    work->unkc9f4_25 = work->unkc9f4_22;
    if (!Touch_IsPressed()) {
        return;
    }
    work->unkc9f4_16 = work->unkc9f4_22;
    work->unkc9f4_28 = 1;
}
