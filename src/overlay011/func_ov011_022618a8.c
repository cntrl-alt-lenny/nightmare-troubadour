#include "game/ov011_shared.h"

typedef struct {
    u8 unk0;
    u8 unk1;
} Offset;

typedef struct {
    u8 pad0[8];
    u32 unk8_0 : 16;
    int unk8_16 : 9;
    u32 unk8_25 : 7;
    int unkc_0 : 9;
} Position;

extern const Offset data_ov011_0226bd84;
extern Offset data_ov011_0226bb54[];
extern Ov011_0226d06c data_ov011_0226d06c;
extern Ov000Object data_ov011_02279968;
extern int data_ov011_0226c2e4[];

extern int func_ov011_02261bb8(void);
extern void func_ov000_021ba074(Ov000Object *model, Ov000Texture *texture);
extern void func_ov000_021bb6b4(Ov000Object *obj, int value);
extern void func_ov000_021bb5d8(Ov000Object *obj, int z);
extern void func_ov000_021bb5c0(Ov000Object *obj, int x, int y);
extern void func_ov000_021bb628(Ov000Object *obj, int a, int b, int c, int d);
extern void func_ov000_021bb670(Ov000Object *self, int x, int y);
extern int func_ov000_021bb710(Ov000Object *obj, int value);
extern void func_ov000_021bb3d8(Ov000Object *obj, int x, int y);

void func_ov011_022618a8(void)
{
    Offset base = data_ov011_0226bd84;
    Ov011_0226d06c *work = &data_ov011_0226d06c;
    int count = func_ov011_02261bb8();
    int state = data_ov011_0227906c.unk9ec_28;
    int y;
    int x;
    int top;
    Ov000Object *obj = &data_ov011_02279968;

    switch (state) {
    case 1: {
        Ov000Texture *texture;
        int limit;
        x = data_ov011_0226bb54[0].unk0 + 46;
        y = data_ov011_0226bb54[0].unk1 + 16 + (count - 1) * 36;

        if (work->unkc9ec_16 == 3) {
            int row = ((int)work->unkc9f4_0 + count - 1) * 8 % 40;
            int column = work->unkc9ec;

            texture = *(Ov000Texture **)work->unk5630[column + row].pad294;
            x = ((Position *)work->padC00C)->unk8_16 + column * 24;
            y = ((Position *)work->padC00C)->unkc_0 + (count - 1) * 28;
            limit = 8;
        } else {
            texture = work->unk0[(count + work->unkc9f0_16 - 1) & 3].unk157c;
            limit = 4;
        }
        if (count > 0 && count < limit + 1) {
            func_ov000_021ba074(obj, texture);
            func_ov000_021bb6b4(obj, 1);
            func_ov000_021bb5d8(obj, 10);
            func_ov000_021bb5c0(obj, 0x12000, 0x18000);
            func_ov000_021bb628(obj, 0, 0, 0x20000, 0x20000);
            func_ov000_021bb670(obj, (x + 9) << 12, (y + 12) << 12);
            func_ov000_021bb710(obj, 24);
            state++;
        } else {
            state = 0;
        }
        /* fall through */
    }
    case 2:
        switch (data_ov011_0226c2e4[0x350]) {
        case 0:
            top = base.unk1 + (work->unkc9ec_24 - 1) * 48;
            break;
        case 1:
            top = base.unk1 + (work->unkc9ec_24 == 3) * 96;
            break;
        case 2:
            top = base.unk1 + (work->unkc9ec_24 == 5) * 72;
            break;
        }
        func_ov000_021bb3d8(obj, base.unk0 << 12, top << 12);
        state++;
        break;
    case 3:
        break;
    }
    work->unkc9ec_28 = state;
}
