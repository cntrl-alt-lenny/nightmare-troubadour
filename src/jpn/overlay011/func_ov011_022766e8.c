#include "../game/ov011_shared.h"
#include "../game/ov011_work.h"
#include "../game/ov000_shared.h"

typedef struct {
    u8 unk0;
    u8 unk1;
} Offset;

extern const Offset data_ov011_022809e4;
extern Offset data_ov011_022807c8[];
extern Ov000Object data_ov011_0228e5c8;

extern int func_ov011_022769f8(void);
extern void func_ov000_021b7ec8(Ov000Object *model, Ov000Texture *texture);
extern void func_ov000_021b9414(Ov000Object *obj, int x, int y);
extern void func_ov000_021b947c(Ov000Object *obj, int a, int b, int c, int d);
extern void func_ov000_021b94c4(Ov000Object *self, int x, int y);
extern void func_ov000_021b9564(Ov000Object *obj, int value);
extern void func_ov000_021b922c(Ov000Object *obj, int x, int y);

void func_ov011_022766e8(void)
{
    Offset base = data_ov011_022809e4;
    Ov011_0226d06c *work = &data_ov011_02281ccc;
    int count = func_ov011_022769f8();
    int state = data_ov011_0228dccc.unk9ec_28;
    int y;
    int x;
    int top;
    Ov000Object *obj = &data_ov011_0228e5c8;

    switch (state) {
    case 1: {
        Ov000Texture *texture;
        int limit;
        x = data_ov011_022807c8[0].unk0 + 46;
        y = data_ov011_022807c8[0].unk1 + 16 + (count - 1) * 36;

        if (work->unkc9ec_16 == 3) {
            int row = ((int)work->unkc9f4_0 + count - 1) * 8 % 40;
            int column = work->unkc9ec;

            texture = work->unk5630.unk0[column + row].unk294;
            x = work->unk5630.unk69e4_16 + column * 24;
            y = work->unk5630.unk69e8_0 + (count - 1) * 28;
            limit = 8;
        } else {
            texture = work->unk0[(count + work->unkc9f0_16 - 1) & 3].unk157c;
            limit = 4;
        }
        if (count > 0 && count < limit + 1) {
            func_ov000_021b7ec8(obj, texture);
            func_ov000_021b9508(obj, 1);
            func_ov000_021b942c(obj, 10);
            func_ov000_021b9414(obj, 0x12000, 0x18000);
            func_ov000_021b947c(obj, 0, 0, 0x20000, 0x20000);
            func_ov000_021b94c4(obj, (x + 9) << 12, (y + 12) << 12);
            func_ov000_021b9564(obj, 24);
            state++;
        } else {
            state = 0;
        }
        /* fall through */
    }
    case 2:
        switch (data_ov011_02280f44.unkd40) {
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
        func_ov000_021b922c(obj, base.unk0 << 12, top << 12);
        state++;
        break;
    case 3:
        break;
    }
    work->unkc9ec_28 = state;
}
