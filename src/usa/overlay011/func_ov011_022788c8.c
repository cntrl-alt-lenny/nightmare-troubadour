#include "../game/ov011_shared.h"
#include "../game/ov011_work.h"
#include "../game/ov000_shared.h"

typedef struct {
    u8 unk0;
    u8 unk1;
} Offset;

extern const Offset data_ov011_02282bc4;
extern Offset data_ov011_022829a8[];
extern Ov000Object data_ov011_022907a8;

extern int func_ov011_02278bd8(void);
extern void func_ov000_021b7fc8(Ov000Object *model, Ov000Texture *texture);
extern void func_ov000_021b9514(Ov000Object *obj, int x, int y);
extern void func_ov000_021b957c(Ov000Object *obj, int a, int b, int c, int d);
extern void func_ov000_021b95c4(Ov000Object *self, int x, int y);
extern void func_ov000_021b9664(Ov000Object *obj, int value);
extern void func_ov000_021b932c(Ov000Object *obj, int x, int y);

void func_ov011_022788c8(void)
{
    Offset base = data_ov011_02282bc4;
    Ov011_0226d06c *work = &data_ov011_02283eac;
    int count = func_ov011_02278bd8();
    int state = data_ov011_0228feac.unk9ec_28;
    int y;
    int x;
    int top;
    Ov000Object *obj = &data_ov011_022907a8;

    switch (state) {
    case 1: {
        Ov000Texture *texture;
        int limit;
        x = data_ov011_022829a8[0].unk0 + 46;
        y = data_ov011_022829a8[0].unk1 + 16 + (count - 1) * 36;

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
            func_ov000_021b7fc8(obj, texture);
            func_ov000_021b9608(obj, 1);
            func_ov000_021b952c(obj, 10);
            func_ov000_021b9514(obj, 0x12000, 0x18000);
            func_ov000_021b957c(obj, 0, 0, 0x20000, 0x20000);
            func_ov000_021b95c4(obj, (x + 9) << 12, (y + 12) << 12);
            func_ov000_021b9664(obj, 24);
            state++;
        } else {
            state = 0;
        }
        /* fall through */
    }
    case 2:
        switch (data_ov011_02283124.unkd40) {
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
        func_ov000_021b932c(obj, base.unk0 << 12, top << 12);
        state++;
        break;
    case 3:
        break;
    }
    work->unkc9ec_28 = state;
}
